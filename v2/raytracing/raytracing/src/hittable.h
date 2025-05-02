#pragma once

#include "ray.h"
#include "aabb.h"

typedef enum
{
	hittable_type_sphere = 0,
	hittable_type_bvh_node = 1
} hittable_type;

typedef struct
{
	vec3 p;
	vec3 normal;
	void* mat; // should be an instance of material_base
	real t;
	real u;
	real v;
	u8 front_face;
} hit_record;

void hit_record_set_face_normal(hit_record* rec, const ray* r, vec3 outward_normal);

typedef struct
{
	u8(*hit)(const void* _this, const ray* r, interval ray_t, hit_record* rec);
	hittable_type type;
	aabb bounding_box;
	u8 pad[sizeof(ray) + sizeof(real)];
	void* _mat_pad; // material_base* padding
} hittable_base;