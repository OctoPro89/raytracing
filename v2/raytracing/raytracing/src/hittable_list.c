#include "hittable_list.h"

#include "sphere.h"
#include "bvh_node.h"

#include <stdlib.h>
#include <memory.h>

hittable_list hittable_list_init(u64 num_objects)
{
	hittable_list list;
	memset(&list, 0, sizeof(hittable_list));
	list.objects = NULL;
	list.num_allocated_objects = num_objects;
	return list;
}

void hittable_list_add(hittable_list* list, const hittable_base* object)
{
	list->objects[list->num_objects++] = *object; // copy object into list
	list->bounding_box = aabb_from_2_aabb(&list->bounding_box, &object->bounding_box);
}

void hittable_list_destroy(hittable_list* list)
{
	list->num_objects = 0;
}

u8 hittable_list_hit(const hittable_list* list, const ray* r, interval ray_t, hit_record* rec)
{
	hit_record temp_rec;
	memset(&temp_rec, 0, sizeof(hit_record));
	u8 hit_anything = false;
	real closest_so_far = ray_t.max;

	for (u64 i = 0; i < list->num_objects; ++i)
	{
		const hittable_base* object = &list->objects[i];

		switch (object->type)
		{
		case hittable_type_sphere:
			const sphere* s = (const sphere*)object;
			if (s->hit(s, r, (interval) { ray_t.min, closest_so_far }, &temp_rec))
			{
				hit_anything = true;
				closest_so_far = temp_rec.t;
				memcpy(rec, &temp_rec, sizeof(hit_record));
			}
			break;
		case hittable_type_bvh_node:
			const bvh_node* node = (const bvh_node*)object;
			if (node->hit(node, r, (interval) { ray_t.min, closest_so_far }, &temp_rec))
			{
				hit_anything = true;
				closest_so_far = temp_rec.t;
				memcpy(rec, &temp_rec, sizeof(hit_record));
			}
		default: { break; }
		}
	}

	return hit_anything;
}