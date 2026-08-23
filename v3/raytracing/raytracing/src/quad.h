#pragma once
#include "common.h"
#include "material.h"
#include <octomath/vec3.h>

typedef struct
{
	u8(*hit)(const void* _this, const ray* r, interval ray_t, hit_record* rec);
	hittable_type type;
	aabb bbox;
	vec3 q;
	vec3 u;
	vec3 v;
	vec3 normal;
	real d;
	vec3 w;
	material_base* mat;
} quad;

quad quad_create(vec3 q, vec3 u, vec3 v, material_base* mat);

u8 quad_hit(const void* _this, const ray* r, interval ray_t, hit_record* rec);