#include "texture.h"

vec3 solid_color_value(const void* _this, real u, real v, vec3 p)
{
	return ((solid_color*)_this)->albedo;
}

vec3 checker_texture_value(const void* _this, real u, real v, vec3 p)
{
	checker_texture* texture = (checker_texture*)_this;
	i32 x_int = (i32)floorf(texture->inv_scale * p.x);
	i32 y_int = (i32)floorf(texture->inv_scale * p.y);
	i32 z_int = (i32)floorf(texture->inv_scale * p.z);

	u8 is_even = (x_int + y_int + z_int) % 2 == 0;

	return is_even ? texture->even->value(texture->even, u, v, p) : texture->odd->value(texture->odd, u, v, p);
}

vec3 noise_texture_value(const void* _this, real u, real v, vec3 p)
{
	noise_texture* texture = (noise_texture*)_this;
	real turbulence = (1.0f + sinf(texture->scale * p.z + 10.0f * perlin_turbulence(texture->noise, p, 7)));
	return vec3_multiply_scalar((vec3) { 0.5f, 0.5f, 0.5f }, turbulence);
}