#pragma once

#include "ray.h"
#include "aabb.h"

typedef enum
{
	hittable_type_sphere = 0,
	hittable_type_bvh_node = 1,
	hittable_type_quad = 2,
	hittable_type_translate = 3,
	hittable_type_rotate_y = 4,
	hittable_type_constant_medium = 5,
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
	u8 _pad[64];
	void* _mat_pad; // material_base* padding
} hittable_base;

typedef struct
{
	u8(*hit)(const void* _this, const ray* r, interval ray_t, hit_record* rec);
	hittable_type type;
	aabb bbox;
	hittable_base* object;
	vec3 offset;
	u8 _pad[48];
} translate;

translate translate_create(hittable_base* object, vec3 offset);
u8 translate_hit(const void* _this, const ray* r, interval ray_t, hit_record* rec);

typedef struct
{
	u8(*hit)(const void* _this, const ray* r, interval ray_t, hit_record* rec);
	hittable_type type;
	aabb bbox;
	hittable_base* object;
	vec3 offset;
	real sin_theta;
	real cos_theta;
	u8 _pad[40];
} rotate_y;

rotate_y rotate_y_create(hittable_base* object, real angle);
u8 rotate_y_hit(const void* _this, const ray* r, interval ray_t, hit_record* rec);