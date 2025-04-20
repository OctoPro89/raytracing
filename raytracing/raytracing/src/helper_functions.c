#include "helper_functions.h"
#include <stdlib.h>

real linear_to_gamma(real linear_component)
{
	if (linear_component > 0.0f)
	{
		return sqrtf(linear_component);
	}

	return 0.0f;
}

void write_color(const vec3* color, u8* image_buf, u64 x, u64 y)
{
	real r = color->x;
	real g = color->y;
	real b = color->z;

	r = linear_to_gamma(r);
	g = linear_to_gamma(g);
	b = linear_to_gamma(b);

	u8 ir = (u8)floor(255.99 * r);
	u8 ig = (u8)floor(255.99 * g);
	u8 ib = (u8)floor(255.99 * b);

	u64 flipped_y = HEIGHT - 1 - y;
	u64 idx = (flipped_y * WIDTH + x) * 4;

	image_buf[idx] = ir;
	image_buf[idx + 1] = ig;
	image_buf[idx + 2] = ib;
	image_buf[idx + 3] = 255;
}

void set_pixel(u8* buffer, int width, int height, int x, int y, u8 r, u8 g, u8 b, u8 a) {
	int flipped_y = height - 1 - y;

	int index = (flipped_y * width + x) * 4;
	buffer[index + 0] = r;
	buffer[index + 1] = g;
	buffer[index + 2] = b;
	buffer[index + 3] = a;
}

real random_real()
{
	return rand() / (RAND_MAX + 1.0f);
}

real random_real_in_range(real min, real max)
{
	return min + (max - min) * random_real();
}

vec3 random_vec3()
{
	return (vec3) { random_real(), random_real(), random_real() };
}

vec3 random_vec3_in_range(real min, real max)
{
	return (vec3) { random_real_in_range(min, max), random_real(min, max), random_real(min, max) };
}

vec3 random_vec3_in_unit_sphere()
{
	while (true)
	{
		vec3 p = random_vec3_in_range(-1.0f, 1.0f);
		if (vec3_magnitude_sq(p) < 1.0f) { return p; }
	}
}

vec3 random_unit_vector()
{
	return vec3_normalize(random_vec3_in_unit_sphere());
}

vec3 random_on_hemisphere(vec3 normal)
{
	vec3 on_unit_sphere = random_unit_vector();
	if (vec3_dot(on_unit_sphere, normal) > 0.0f) { return on_unit_sphere; }
	else { return vec3_negate(on_unit_sphere); }
}

vec3 random_in_unit_disk()
{
	while (true)
	{
		vec3 p = (vec3){ random_real_in_range(-1.0f, 1.0f), random_real_in_range(-1.0f, 1.0f), 0.0f };
		if (vec3_magnitude_sq(p) < 1.0f) { return p; }
	}
}

vec3 sample_square()
{
	return (vec3) { random_real() - 0.5f, random_real() - 0.5f, 0.0f };
}

u8 vec3_near_zero(vec3 v)
{
	float s = 1e-5f;
	return (fabsf(v.x) < s) && (fabsf(v.y) < s) && (fabsf(v.z) < s);
}