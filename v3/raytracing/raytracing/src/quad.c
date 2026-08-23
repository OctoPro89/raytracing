#include "quad.h"

quad quad_create(vec3 q, vec3 u, vec3 v, material_base* mat)
{
	quad out = { 0 };
	out.type = hittable_type_quad;
	out.q = q;
	out.u = u;
	out.v = v;
	out.mat = mat;
	out.hit = quad_hit;

	// compute the bounding box of all four vertices
	aabb bbox_diagonal1 = aabb_from_2_vec3(q, vec3_add(q, vec3_add(u, v)));
	aabb bbox_diagonal2 = aabb_from_2_vec3(vec3_add(q, u), vec3_add(q, v));
	out.bbox = aabb_from_2_aabb(&bbox_diagonal1, &bbox_diagonal2);

	vec3 n = vec3_cross(u, v);
	out.normal = vec3_normalize(n);

	out.w = vec3_divide_scalar(n, vec3_dot(n, n));
	out.d = vec3_dot(out.normal, out.q);

	return out;
}

static inline u8 is_interior(real a, real b, hit_record* rec)
{
	interval unit_interval;
	unit_interval.min = 0.0f;
	unit_interval.max = 1.0f;

	// given the hit point in plane coordinates, return false if it is outside
	// the primitive, otherwise set the hit record UV coords etc
	if ((!interval_contains(&unit_interval, a)) || (!interval_contains(&unit_interval, b))) { return false; }

	rec->u = a;
	rec->v = b;
	return true;
}

#include <stdio.h>

u8 quad_hit(const void* _this, const ray* r, interval ray_t, hit_record* rec)
{
	quad* _this_ = (quad*)_this;
	real denom = vec3_dot(_this_->normal, r->direction);

	// no hit if the ray is parralel to the plane
	if (fabsf(denom) < 1e-8) { return false; }

	// return false if the hit point parameter t is outside the ray interval
	real t = (_this_->d - vec3_dot(_this_->normal, r->origin)) / denom;
	if (!interval_contains(&ray_t, t)) { return false; }

	// determine if the hit point lies within the planar shape using its plane coordinates
	vec3 intersection = ray_at(r, t);
	vec3 planar_hitpt_vector = vec3_subtract(intersection, _this_->q);
	real alpha = vec3_dot(_this_->w, vec3_cross(planar_hitpt_vector, _this_->v));
	real beta = vec3_dot(_this_->w, vec3_cross(_this_->u, planar_hitpt_vector));

	if (!is_interior(alpha, beta, rec)) { return false; }

	// ray his the 2D shape
	rec->t = t;
	rec->p = intersection;
	rec->mat = _this_->mat;
	hit_record_set_face_normal(rec, r, _this_->normal);
	return true;
}