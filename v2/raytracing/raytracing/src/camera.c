// TODO: fix WIDTH and HEIGHT usage

#include "camera.h"

#include <stdlib.h>
#include <stdio.h>

#include "helper_functions.h"
#include "material.h"

#include <octomath/radians.h>

// TEMPORARY
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

void camera_init(camera* cam)
{
	// determine viewport dimensions
	real theta = degrees_to_radians(cam->vfov);
	real h = tanf(theta / 2.0f);
	real viewport_height = 2.0f * h * cam->focus_dist;
	real viewport_width = viewport_height * ((real)WIDTH / HEIGHT);

	// calculate bases vectors
	cam->w = vec3_normalize(vec3_subtract(cam->lookfrom, cam->lookat));
	cam->u = vec3_normalize(vec3_cross(cam->vup, cam->w));
	cam->v = vec3_cross(cam->w, cam->u);

	cam->pixel_samples_scale = 1.0f / cam->samples_per_pixel;

	cam->center = cam->lookfrom;

	// calculate vectors across the horizontal and down the vertical viewport edges
	vec3 viewport_u = vec3_multiply_scalar(cam->u, viewport_width);
	vec3 viewport_v = vec3_multiply_scalar(vec3_negate(cam->v), viewport_height);

	cam->pixel_delta_u = vec3_divide_scalar(viewport_u, WIDTH);
	cam->pixel_delta_v = vec3_divide_scalar(viewport_v, HEIGHT);

	// calculate the location of the upper left pixel
	vec3 viewport_upper_left = vec3_subtract(cam->center, vec3_multiply_scalar(cam->w, cam->focus_dist));
	viewport_upper_left = vec3_subtract(viewport_upper_left, vec3_divide_scalar(viewport_u, 2));
	viewport_upper_left = vec3_subtract(viewport_upper_left, vec3_divide_scalar(viewport_v, 2));

	cam->pixel00_loc = viewport_upper_left;
	cam->pixel00_loc = vec3_add(cam->pixel00_loc, vec3_multiply_scalar(cam->pixel_delta_u, 0.5f));
	cam->pixel00_loc = vec3_add(cam->pixel00_loc, vec3_multiply_scalar(cam->pixel_delta_v, 0.5f));

	real defocus_radius = cam->focus_dist * tanf(degrees_to_radians(cam->defocus_angle / 2));
	cam->defocus_disk_u = vec3_multiply_scalar(cam->u, defocus_radius);
	cam->defocus_disk_v = vec3_multiply_scalar(cam->v, defocus_radius);
}

static vec3 ray_color(const camera* cam, ray r, u64 depth, const hittable_list* world)
{
	if (depth <= 0) { return (vec3) { 0.0f, 0.0f, 0.0f }; }

	hit_record rec;

	if (hittable_list_hit(world, &r, (interval) { 0.001f, infinity }, &rec))
	{
		ray scattered = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f };
		vec3 attenuation = { 0.0f, 0.0f, 0.0f };
		material_base* mtl_base = (material_base*)rec.mat;
		vec3 color_from_emission = { 0.0f, 0.0f, 0.0f };
		if (mtl_base->type == material_type_diffuse_light)
		{
			color_from_emission = mtl_base->emitted(mtl_base, rec.u, rec.v, rec.p);
		}
		else if (mtl_base->scatter(mtl_base, &r, &rec, &attenuation, &scattered))
		{
			return vec3_add(color_from_emission, vec3_multiply(ray_color(cam, scattered, depth - 1, world), attenuation));
		}
		
		return color_from_emission;
		/*
		ray scattered = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f };
		vec3 attenuation = { 0.0f, 0.0f, 0.0f };
		material_base* mtl_base = (material_base*)rec.mat;
		if (mtl_base->scatter(mtl_base, &r, &rec, &attenuation, &scattered))
		{
			return vec3_multiply(ray_color(cam, scattered, depth - 1, world), attenuation);
		}

		return (vec3) { 0.0f, 0.0f, 0.0f };
		*/
	}

	return cam->background;

	/*
	vec3 unit_direction = vec3_normalize(r.direction);
	vec3 white = { 1.0f, 1.0f, 1.0f };
	vec3 blue = { 0.5f, 0.7f, 1.0f };

	real a = 0.5f * (unit_direction.y + 1.0f);

	vec3 blended = vec3_add(
		vec3_multiply_scalar(white, 1.0f - a),
		vec3_multiply_scalar(blue, a)
	);

	return blended;
	*/
}

static vec3 defocus_disk_sample(const camera* cam)
{
	vec3 p = random_in_unit_disk();
	return vec3_add(cam->center, vec3_add(vec3_multiply_scalar(cam->defocus_disk_u, p.x), vec3_multiply_scalar(cam->defocus_disk_v, p.y)));
}

static ray get_ray(const camera* cam, u64 i, u64 j)
{
	// construct a camera ray originating from the defocus disk and directed
	// at a randomly sampled point aroudn the pixel location i, j
	vec3 offset = sample_square();
	
	vec3 pixel_sample = cam->pixel00_loc;

	vec3 offset_u = vec3_multiply_scalar(cam->pixel_delta_u, (real)i + offset.x);
	vec3 offset_v = vec3_multiply_scalar(cam->pixel_delta_v, (real)j + offset.y);

	pixel_sample = vec3_add(pixel_sample, offset_u);
	pixel_sample = vec3_add(pixel_sample, offset_v);

	vec3 ray_origin = (cam->defocus_angle <= 0.0f) ? cam->center : defocus_disk_sample(cam);
	vec3 ray_direction = vec3_subtract(pixel_sample, ray_origin);
	real ray_time = random_real();

	return (ray) { ray_origin, ray_direction, ray_time };
}

void camera_render_image(const camera* cam, u8* image_buffer, const hittable_list* world)
{
	for (u64 j = 0; j < HEIGHT; ++j)
	{
		printf("Scanlines remaining: %llu\n", HEIGHT - j);
		for (u64 i = 0; i < WIDTH; ++i)
		{
			vec3 col = { 0.0f, 0.0f, 0.0f };
			for (u64 sample = 0; sample < cam->samples_per_pixel; ++sample)
			{
				ray r = get_ray(cam, i, j);
				col = vec3_add(col, ray_color(cam, r, cam->max_depth, world));
			}

			col = vec3_multiply_scalar(col, cam->pixel_samples_scale);
			write_color(&col, image_buffer, i, j);
		}
	}
}

typedef struct
{
	u64 start_y;
	u64 end_y;
	const camera* cam;
	u8* image_buffer;
	const hittable_list* world;
} render_task;

DWORD WINAPI camera_render_tile_proc(LPVOID lp_param)
{
	render_task* task = (render_task*)lp_param;
	for (u64 j = task->start_y; j < task->end_y; ++j)
	{
		for (u64 i = 0; i < WIDTH; ++i)
		{
			vec3 col = { 0.0f, 0.0f, 0.0f };
			for (u64 sample = 0; sample < task->cam->samples_per_pixel; ++sample)
			{
				ray r = get_ray(task->cam, i, j);
				col = vec3_add(col, ray_color(task->cam, r, task->cam->max_depth, task->world));
			}

			col = vec3_multiply_scalar(col, task->cam->pixel_samples_scale);
			write_color(&col, task->image_buffer, i, j);
		}
	}

	return 0;
}

void camera_render_image_multithreaded(const camera* cam, u8* image_buffer, const hittable_list* world)
{
	SYSTEM_INFO sys_info;
	GetSystemInfo(&sys_info);
	u32 num_threads = sys_info.dwNumberOfProcessors;
	u64 rows_per_thread = HEIGHT / num_threads;

	HANDLE* thread_handles = malloc(sizeof(HANDLE) * num_threads);
	render_task* tasks = malloc(sizeof(render_task) * num_threads);

	printf("Rendering using %u threads.\n", num_threads);

	for (u32 i = 0; i < num_threads; ++i)
	{
		u64 start_y = i * rows_per_thread;
		u64 end_y = (i == num_threads - 1) ? HEIGHT : start_y + rows_per_thread;

		tasks[i].start_y = start_y;
		tasks[i].end_y = end_y;
		tasks[i].cam = cam;
		tasks[i].image_buffer = image_buffer;
		tasks[i].world = world;

		thread_handles[i] = CreateThread(
			NULL,
			0,
			camera_render_tile_proc,
			&tasks[i],
			0,
			NULL
		);
	}

	// Wait for all threads to finish
	WaitForMultipleObjects(num_threads, thread_handles, TRUE, INFINITE);

	// Cleanup
	for (u32 i = 0; i < num_threads; ++i)
	{
		CloseHandle(thread_handles[i]);
	}
	free(thread_handles);
	free(tasks);
}