#include "bvh_node.h"
#include "helper_functions.h"

#include <memory.h>
#include <stdlib.h>

static i8 box_compare(const void* a, const void* b, u8 axis_index)
{
	const hittable_base* a_base = *(const hittable_base**)a;
	const hittable_base* b_base = *(const hittable_base**)b;

	const interval* a_axis_interval = aabb_axis_interval(&a_base->bounding_box, axis_index);
	const interval* b_axis_interval = aabb_axis_interval(&b_base->bounding_box, axis_index);
	
	real diff = a_axis_interval->min - b_axis_interval->min;
	return (diff < 0.0f) ? -1 : (diff > 0.0f) ? 1 : 0;
}

static i8 box_x_compare(const void* a, const void* b) { return box_compare(a, b, 0); }
static i8 box_y_compare(const void* a, const void* b) { return box_compare(a, b, 1); }
static i8 box_z_compare(const void* a, const void* b) { return box_compare(a, b, 2); }

bvh_node* bvh_node_create(hittable_base** objects, u64 start, u64 end)
{
	bvh_node* node = malloc(sizeof(bvh_node));
	memset(node, 0, sizeof(bvh_node));

	node->type = hittable_type_bvh_node;
	node->hit = bvh_node_hit;
	node->bounding_box = aabb_empty;
	for (u64 object_index = start; object_index < end; ++object_index)
	{
		node->bounding_box = aabb_from_2_aabb(&node->bounding_box, &objects[object_index]->bounding_box);
	}

	u8 axis = aabb_longest_axis(&node->bounding_box);

	i8 (*comparator)(const void*, const void*) = (axis == 0) ? box_x_compare : (axis == 1) ? box_y_compare : box_z_compare;

	u64 object_span = end - start;

	if (object_span == 1)
	{
		node->left = node->right = objects[start];
	}
	else if (object_span == 2)
	{
		node->left = objects[start];
		node->right = objects[start + 1];
	}
	else
	{
		sort_items(objects + start, object_span, sizeof(hittable_base*), comparator);

		u64 mid = start + object_span / 2;
		node->left = (hittable_base*)bvh_node_create(objects, start, mid);
		node->right = (hittable_base*)bvh_node_create(objects, mid, end);
	}

	return node;
}

void bvh_node_destroy(bvh_node* node)
{
	if (!node) return;

	if (node->left->type == hittable_type_bvh_node)
		bvh_node_destroy((bvh_node*)node->left);

	if (node->right->type == hittable_type_bvh_node)
		bvh_node_destroy((bvh_node*)node->right);

	free(node);
}

u8 bvh_node_hit(const void* _this, const ray* r, interval ray_t, hit_record* rec)
{
	bvh_node* _this_ = (bvh_node*)_this;
	if (!aabb_intersects(&_this_->bounding_box, r, ray_t)) { return false; }

	u8 hit_left = _this_->left->hit(_this_->left, r, ray_t, rec);
	u8 hit_right = _this_->right->hit(_this_->right, r, (interval) { ray_t.min, hit_left ? rec->t : ray_t.max }, rec);

	return hit_left || hit_right;
}