#include "helper_functions.h"
#include <stdlib.h>
#include <string.h>

static real linear_to_gamma(real linear_component)
{
	if (linear_component > 0.0f)
	{
		return sqrtf(linear_component);
	}

	return 0.0f;
}

void write_color(const vec3* color, u8* image_buf, u64 x, u64 y)
{
	real r = linear_to_gamma(color->x);
	real g = linear_to_gamma(color->y);
	real b = linear_to_gamma(color->z);

	r = fminf(r, 0.999f);
	g = fminf(g, 0.999f);
	b = fminf(b, 0.999f);

	u8 ir = (u8)(256.0f * r);
	u8 ig = (u8)(256.0f * g);
	u8 ib = (u8)(256.0f * b);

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

u8 random_u8()
{
	return (u8)(random_real() * 256.0f);
}

u8 random_u8_in_range(u8 min, u8 max)
{
	return (u8)random_real_in_range((real)min, (real)max + 1.0f);
}

i32 random_i32()
{
	return (i32)random_real();
}

i32 random_i32_in_range(i32 min, i32 max)
{
	return (i32)random_real_in_range((real)min, (real)max + 1.0f);
}

vec3 random_vec3()
{
	return (vec3) { random_real(), random_real(), random_real() };
}

vec3 random_vec3_in_range(real min, real max)
{
	return (vec3) {
		random_real_in_range(min, max),
		random_real_in_range(min, max),
		random_real_in_range(min, max)
	};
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

static void swap(void* a, void* b, u64 len)
{
	u8* p = a, * q = b, tmp;
	for (u64 i = 0; i != len; ++i)
	{
		tmp = p[i];
		p[i] = q[i];
		q[i] = tmp;
	}
}

static u64 partition(char* base, u64 size, i8 (*cmp)(const void*, const void*), u64 low, u64 high) {
	char* pivot = base + high * size;
	u64 i = low;

	for (u64 j = low; j < high; j++)
	{
		if (cmp(base + j * size, pivot) < 0)
		{
			swap(base + i * size, base + j * size, size);
			i++;
		}
	}
	swap(base + i * size, base + high * size, size);
	return i;
}

// Recursive quicksort
static void quicksort(char* base, u64 size, i8 (*cmp)(const void*, const void*), u64 low, u64 high) {
	if (low < high)
	{
		u64 pivot_index = partition(base, size, cmp, low, high);
		if (pivot_index > 0) { quicksort(base, size, cmp, low, pivot_index - 1); }
		quicksort(base, size, cmp, pivot_index + 1, high);
	}
}

void sort_items(void* base, u64 count, u64 size, i8 (*cmp)(const void*, const void*))
{
	if (count > 1)
		quicksort((char*)base, size, cmp, 0, count - 1);
}