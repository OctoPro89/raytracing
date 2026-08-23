#pragma once

#include "aabb.h"
#include "hittable.h"
#include "hittable_list.h"

typedef struct
{
	u8(*hit)(const void* _this, const ray* r, interval ray_t, hit_record* rec);
	hittable_type type;
	aabb bounding_box;
	hittable_base* left;
	hittable_base* right;
	u8 _pad[50]; // add padding accordingly
} bvh_node;

bvh_node* bvh_node_create(hittable_base** objects, u64 start, u64 end);
void bvh_node_destroy(bvh_node* node);

#define bvh_node_from_hittable_list(_hittable_list_p) bvh_node_create(&_hittable_list_p.objects, 0, _hittable_list_p.num_objects);

u8 bvh_node_hit(const void* _this, const ray* r, interval ray_t, hit_record* rec);