#include "sphere.h"

sphere sphere_stationary(vec3 static_center, real radius, material_base* mat)
{
	sphere s = { 0 };
	s.center = (ray){ static_center, (vec3) { 0.0f, 0.0f, 0.0f } };
	s.mat = mat;
	s.radius = radius;
	s.hit = sphere_hit;
	s.type = hittable_type_sphere;
	vec3 rvec = (vec3){ s.radius, s.radius, s.radius };
	s.bounding_box = aabb_from_2_vec3(vec3_subtract(static_center, rvec), vec3_add(static_center, rvec));

	return s;
}

sphere sphere_moving(vec3 center1, vec3 center2, real radius, material_base* mat)
{
	sphere s = { 0 };
	s.center = (ray){ center1, vec3_subtract(center2, center1) };
	s.mat = mat;
	s.radius = radius;
	s.hit = sphere_hit;
	s.type = hittable_type_sphere;
	vec3 rvec = (vec3){ s.radius, s.radius, s.radius };

	aabb box1 = aabb_from_2_vec3(vec3_subtract(ray_at(&s.center, 0), rvec), vec3_add(ray_at(&s.center, 0), rvec));
	aabb box2 = aabb_from_2_vec3(vec3_subtract(ray_at(&s.center, 1), rvec), vec3_add(ray_at(&s.center, 1), rvec));

	s.bounding_box = aabb_from_2_aabb(&box1, &box2);

	return s;
}

u8 sphere_hit(const void* _this, const ray* r, interval ray_t, hit_record* rec)
{
	sphere* _this_ = (sphere*)_this;
	vec3 current_center = ray_at(&_this_->center, r->time);
	vec3 oc = vec3_subtract(current_center, r->origin);
	float a = vec3_magnitude_sq(r->direction);
	float h = vec3_dot(r->direction, oc);
	float c = vec3_magnitude_sq(oc) - _this_->radius * _this_->radius;
	float discriminant = h * h - a * c;
	
	if (discriminant < 0)
	{
		return false;
	}
	
	real sqrtd = sqrtf(discriminant);

	// Find the nearest root that lies in the acceptable range
	real root = (h - sqrtd) / a;
	if (!interval_surrounds(&ray_t, root))
	{
		root = (h + sqrtd) / a;
		if (!interval_surrounds(&ray_t, root))
		{
			return false;
		}
	}

	rec->t = root;
	rec->p = ray_at(r, rec->t);
	vec3 outward_normal = vec3_divide_scalar(vec3_subtract(rec->p, current_center), _this_->radius);
	hit_record_set_face_normal(rec, r, outward_normal);
	sphere_get_uv(outward_normal, &rec->u, &rec->v);
	rec->mat = _this_->mat;

	return true;
}

void sphere_get_uv(vec3 p, real* u, real* v)
{
	real theta = acosf(-p.y);
	real phi = atan2f(-p.z, p.x) + (real)PI;

	*u = phi / (2 * (real)PI);
	*v = theta / (real)PI;
}