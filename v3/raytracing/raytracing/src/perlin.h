#pragma once
#include "common.h"
#include <octomath/vec3.h>

#define point_count 256

typedef struct
{
	vec3 randvec[point_count];
	i32 perm_x[point_count];
	i32 perm_y[point_count];
	i32 perm_z[point_count];
} perlin;

perlin perlin_create();
real perlin_noise(const perlin* n, vec3 p);
real perlin_turbulence(const perlin* n, vec3 p, i32 depth);