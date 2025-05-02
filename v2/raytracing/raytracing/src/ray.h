#pragma once
#include "common.h"
#include <octomath/vec3.h>

typedef struct
{
	vec3 origin;
	vec3 direction;
	real time;
} ray;

vec3 ray_at(const ray* ray, real t);