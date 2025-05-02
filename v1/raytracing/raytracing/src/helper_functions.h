#pragma once
#include "common.h"
#include <octomath/vec3.h>

void write_color(const vec3* color, u8* image_buf, u64 x, u64 y);
void set_pixel(u8* buffer, int width, int height, int x, int y, u8 r, u8 g, u8 b, u8 a);
real random_real();
real random_real_in_range(real min, real max);
vec3 random_vec3();
vec3 random_vec3_in_unit_sphere();
vec3 random_vec3_in_range(real min, real max);
vec3 random_unit_vector();
vec3 random_on_hemisphere(vec3 normal);
vec3 random_in_unit_disk();
vec3 sample_square();
u8 vec3_near_zero(vec3 v);