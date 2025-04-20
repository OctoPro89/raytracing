#pragma once
#include "common.h"
#include "material.h"

#include <octomath/vec3.h>

typedef struct
{
	u8(*hit)(const void* _this, const ray* r, interval ray_t, hit_record* rec);
	hittable_type type;
	vec3 center;
	real radius; // radius must be above zero
	material_base* mat;
} sphere;

u8 sphere_hit(const void* _this, const ray* r, interval ray_t, hit_record* rec);