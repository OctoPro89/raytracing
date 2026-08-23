#include "aabb.h"

static void pad_to_minimums(aabb* a)
{
    // adjust aabb so that no side is narrower than some delta
    real delta = 0.0001f;
    if (interval_size(&a->x) < delta) { a->x = interval_expand(&a->x, delta); }
    if (interval_size(&a->y) < delta) { a->y = interval_expand(&a->y, delta); }
    if (interval_size(&a->z) < delta) { a->z = interval_expand(&a->z, delta); }
}

aabb aabb_from_2_vec3(vec3 a, vec3 b)
{
    aabb out = { 0 };

    out.x = (a.x <= b.x) ? (interval) { a.x, b.x } : (interval) { b.x, a.x };
    out.y = (a.y <= b.y) ? (interval) { a.y, b.y } : (interval) { b.y, a.y };
    out.z = (a.z <= b.z) ? (interval) { a.z, b.z } : (interval) { b.z, a.z };

    pad_to_minimums(&out);

    return out;
}

aabb aabb_from_2_aabb(const aabb* a1, const aabb* a2)
{
    aabb out = { 0 };

    out.x = interval_enclose(&a1->x, &a2->x);
    out.y = interval_enclose(&a1->y, &a2->y);
    out.z = interval_enclose(&a1->z, &a2->z);

    pad_to_minimums(&out);

    return out;
}

const interval* aabb_axis_interval(const aabb* a, u8 n)
{
    if (n == 1) { return &a->y; }
    if (n == 2) { return &a->z; }

    return &a->x;
}

u8 aabb_longest_axis(const aabb* a1)
{
    // returns the index of the longest axis of the bounding box
    if (interval_size(&a1->x) > interval_size(&a1->y)) { return interval_size(&a1->x) > interval_size(&a1->z) ? 0 : 2; }
    else { return interval_size(&a1->y) > interval_size(&a1->z) ? 1 : 2; }
}

u8 aabb_intersects(const aabb* a1, const ray* r, interval ray_t)
{
    const vec3* ray_origin = &r->origin;
    const vec3* ray_dir = &r->direction;

    for (u8 axis = 0; axis < 3; ++axis)
    {
        const interval* ax = aabb_axis_interval(a1, axis);
        const real adinv = 1.0f / ((real*)&ray_dir->x)[axis];

        real t0 = (ax->min - ((real*)&ray_origin->x)[axis]) * adinv;
        real t1 = (ax->max - ((real*)&ray_origin->x)[axis]) * adinv;

        if (t0 < t1)
        {
            if (t0 > ray_t.min) { ray_t.min = t0; }
            if (t1 < ray_t.max) { ray_t.max = t1; }
        }
        else
        {
            if (t1 > ray_t.min) { ray_t.min = t1; }
            if (t0 < ray_t.max) { ray_t.max = t0; }
        }

        if (ray_t.max <= ray_t.min) { return false; }
    }

    return true;
}