#pragma once

#include "hittable.h"
#include "material.h"
#include "texture.h"

typedef struct
{
	u8(*hit)(const void* _this, const ray* r, interval ray_t, hit_record* rec);
	hittable_type type;
	aabb bounding_box;
	hittable_base* boundary;
	real neg_inv_density;
	material_base* phase_function;
	isotropic iso;
	solid_color sc;
	u8 _pad[16];
} constant_medium;

void constant_medium_from_texture(constant_medium* out, hittable_base* boundary, real density, texture* tex);
void constant_medium_from_color(constant_medium* out, hittable_base* boundary, real density, vec3 albedo);
u8 constant_medium_hit(const void* _this, const ray* r, interval ray_t, hit_record* rec);