#include "ray.h"

vec3 ray_at(const ray* ray, real t)
{
	return vec3_add(ray->origin, vec3_multiply_scalar(ray->direction, t));
}