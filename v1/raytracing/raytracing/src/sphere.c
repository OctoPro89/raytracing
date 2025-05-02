#include "sphere.h"

u8 sphere_hit(const void* _this, const ray* r, interval ray_t, hit_record* rec)
{
	sphere* _this_ = (sphere*)_this;
	vec3 oc = vec3_subtract(_this_->center, r->origin);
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
	vec3 outward_normal = vec3_divide_scalar(vec3_subtract(rec->p, _this_->center), _this_->radius);
	hit_record_set_face_normal(rec, r, outward_normal);
	rec->mat = _this_->mat;

	return true;
}