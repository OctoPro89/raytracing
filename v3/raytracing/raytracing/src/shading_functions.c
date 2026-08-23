#include "shading_functions.h"

vec3 reflect(vec3 v, vec3 n)
{
	vec3 v1 = vec3_multiply_scalar(n, 2.0f * vec3_dot(v, n));
	return vec3_subtract(v, v1);
}

vec3 refract(vec3 uv, vec3 n, real etai_over_etat)
{
	real cos_theta = fminf(vec3_dot(vec3_negate(uv), n), 1.0f);
	vec3 r_out_perp = vec3_multiply_scalar(vec3_add(uv, vec3_multiply_scalar(n, cos_theta)), etai_over_etat);
	vec3 r_out_parallel = vec3_multiply_scalar(n, -sqrtf(fabsf(1.0f - vec3_magnitude_sq(r_out_perp))));
	return vec3_add(r_out_perp, r_out_parallel);
}

real reflectance(real cosine, real refraction_index)
{
	// use schlick's approximation for reflectance
	real r0 = (1.0f - refraction_index) / (1.0f + refraction_index);
	r0 = r0 * r0;
	return r0 + (1.0f - r0) * powf((1.0f - cosine), 5.0f);
}