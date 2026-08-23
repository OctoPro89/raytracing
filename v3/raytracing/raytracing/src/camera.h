#pragma once
#include "hittable_list.h"

typedef struct
{
	u64 max_depth;
	u64 samples_per_pixel; // number of random samples per pixel
	u64 image_width;
	u64 image_height;
	real aspect_ratio;
	real vfov; // vertical field of view
	real defocus_angle; // variation of angle of rays through each pixel
	real focus_dist; // distance from camera lookfrom point to plane of perfect focus
	vec3 lookfrom; // point camera is looking form
	vec3 lookat; // point camera should look to
	vec3 vup; // up vector

	real pixel_samples_scale;
	vec3 pixel00_loc; // location of pixel 0, 0
	vec3 pixel_delta_u; // offset to pixel to the right
	vec3 pixel_delta_v; // offset to pixel below
	vec3 center; // camera's center
	vec3 u, v, w;
	vec3 defocus_disk_u; // defocus disk horizontal radius
	vec3 defocus_disk_v; // defocus disk vertical radius
	vec3 background; // scene background color
} camera;

void camera_init(camera* cam); // set camera image width, height, aspect ratio, and center before doing this
void camera_render_image(const camera* cam, u8* image_buffer, const hittable_list* world);
void camera_render_image_multithreaded(const camera* cam, u8* image_buffer, const hittable_list* world);