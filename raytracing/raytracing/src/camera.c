#include "camera.h"

#include <stdlib.h>
#include <stdio.h>

#include "helper_functions.h"
#include "material.h"

#include <octomath/radians.h>

void camera_init(camera* cam)
{
	// determine viewport dimensions
	real focal_length = vec3_magnitude(vec3_subtract(cam->lookfrom, cam->lookat));
	real theta = degrees_to_radians(cam->vfov);
	real h = tanf(theta / 2.0f);
	real viewport_height = 2.0f * h * focal_length;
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
	vec3 viewport_upper_left = vec3_subtract(cam->center, vec3_multiply_scalar(cam->w, focal_length));
	viewport_upper_left = vec3_subtract(viewport_upper_left, vec3_divide_scalar(viewport_u, 2));
	viewport_upper_left = vec3_subtract(viewport_upper_left, vec3_divide_scalar(viewport_v, 2));

	cam->pixel00_loc = viewport_upper_left;
	cam->pixel00_loc = vec3_add(cam->pixel00_loc, vec3_multiply_scalar(cam->pixel_delta_u, 0.5f));
	cam->pixel00_loc = vec3_add(cam->pixel00_loc, vec3_multiply_scalar(cam->pixel_delta_v, 0.5f));
}

static vec3 ray_color(ray r, u64 depth, const hittable_list* world)
{
	if (depth <= 0) { return (vec3) { 0.0f, 0.0f, 0.0f }; }

	hit_record rec;
	if (hittable_list_hit(world, &r, (interval) { 0.001f, infinity }, &rec))
	{
		ray scattered = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
		vec3 attenuation = { 0.0f, 0.0f, 0.0f };
		material_base* mtl_base = (material_base*)rec.mat;
		if (mtl_base->scatter(mtl_base, &r, &rec, &attenuation, &scattered))
		{
			return vec3_multiply(ray_color(scattered, depth - 1, world), attenuation);
		}

		return (vec3) { 0.0f, 0.0f, 0.0f };
	}

	vec3 unit_direction = vec3_normalize(r.direction);
	vec3 white = { 1.0f, 1.0f, 1.0f };
	vec3 blue = { 0.5f, 0.7f, 1.0f };

	real a = 0.5f * (unit_direction.y + 1.0f);

	vec3 blended = vec3_add(
		vec3_multiply_scalar(white, 1.0f - a),
		vec3_multiply_scalar(blue, a)
	);

	return blended;
}

static ray get_ray(camera* cam, u64 i, u64 j)
{
	vec3 offset = sample_square();
	
	vec3 pixel_sample = cam->pixel00_loc;

	vec3 offset_u = vec3_multiply_scalar(cam->pixel_delta_u, (real)i + offset.x);
	vec3 offset_v = vec3_multiply_scalar(cam->pixel_delta_v, (real)j + offset.y);

	pixel_sample = vec3_add(pixel_sample, offset_u);
	pixel_sample = vec3_add(pixel_sample, offset_v);

	vec3 ray_origin = cam->center;
	vec3 ray_direction = vec3_subtract(pixel_sample, ray_origin);

	return (ray) { ray_origin, ray_direction };
}

void camera_render_image(camera* cam, u8* image_buffer, const hittable_list* world)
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
				col = vec3_add(col, ray_color(r, cam->max_depth, world));
			}

			col = vec3_multiply_scalar(col, cam->pixel_samples_scale);
			write_color(&col, image_buffer, i, j);
		}
	}
}