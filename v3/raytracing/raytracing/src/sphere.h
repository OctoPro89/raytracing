#pragma once
#include "common.h"
#include "material.h"

#include <octomath/vec3.h>

typedef struct
{
	u8(*hit)(const void* _this, const ray* r, interval ray_t, hit_record* rec);
	hittable_type type;
	aabb bounding_box;
	ray center;
	real radius; // radius must be above zero
	u8 _pad[32]; // add padding accordingly
	material_base* mat;
} sphere;

sphere sphere_stationary(vec3 static_center, real radius, material_base* mat);
sphere sphere_moving(vec3 center1, vec3 center2, real radius, material_base* mat);

u8 sphere_hit(const void* _this, const ray* r, interval ray_t, hit_record* rec);

void sphere_get_uv(vec3 p, real* u, real* v);