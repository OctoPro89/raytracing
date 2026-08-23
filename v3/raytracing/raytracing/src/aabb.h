#pragma once
#include "common.h"
#include "interval.h"
#include "ray.h"
#include <octomath/vec3.h>

typedef struct
{
	interval x, y, z;
} aabb;

aabb aabb_from_2_vec3(vec3 a, vec3 b);
aabb aabb_from_2_aabb(const aabb* a1, const aabb* a2);
const interval* aabb_axis_interval(const aabb* a, u8 n);
u8 aabb_longest_axis(const aabb* a1);
u8 aabb_intersects(const aabb* a1, const ray* r, interval ray_t);

#define aabb_empty (aabb) { interval_empty, interval_empty, interval_empty }
#define aabb_universe (aabb) { interval_universe, interval_universe, interval_universe }