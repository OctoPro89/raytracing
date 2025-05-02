#pragma once
#include "hittable.h"

typedef struct
{
	hittable_base* objects;
	u64 num_objects;
} hittable_list;

hittable_list hittable_list_init(u64 num_objects);
void hittable_list_destroy(hittable_list* list);
u8 hittable_list_hit(const hittable_list* list, const ray* r, interval ray_t, hit_record* rec);