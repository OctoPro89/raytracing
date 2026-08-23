#include "hittable.h"

#include <stdlib.h>
#include <memory.h>

#include <octomath/radians.h>
#include <octomath/degrees.h>

void hit_record_set_face_normal(hit_record* rec, const ray* r, vec3 outward_normal)
{
	// outward_normal is assumed to have unit length
	rec->front_face = vec3_dot(r->direction, outward_normal) < 0.0f;
	rec->normal = rec->front_face ? outward_normal : vec3_negate(outward_normal);
}

translate translate_create(hittable_base* object, vec3 offset)
{
	translate out;
	out.offset = offset;
	out.hit = translate_hit;
	out.object = object;
	out.type = hittable_type_translate;
	out.bbox = (aabb){
		(interval) { object->bounding_box.x.min + offset.x, object->bounding_box.x.max + offset.x },
		(interval) { object->bounding_box.y.min + offset.y, object->bounding_box.y.max + offset.y },
		(interval) { object->bounding_box.z.min + offset.z, object->bounding_box.z.max + offset.z }
	};

	return out;
}

u8 translate_hit(const void* _this, const ray* r, interval ray_t, hit_record* rec)
{
	const translate* _this_ = (translate*)_this;
	// move the ray backwards by the offset
	ray offset_r;
	offset_r.origin = vec3_subtract(r->origin, _this_->offset);
	offset_r.direction = r->direction;
	offset_r.time = r->time;

	// dtermine whether an intersection exists along the offset ray
	if (!_this_->object->hit(_this_->object, &offset_r, ray_t, rec)) { return false; }

	// move the intersection point forwards by the offset
	rec->p = vec3_add(rec->p, _this_->offset);

	return true;
}

rotate_y rotate_y_create(hittable_base* object, real angle)
{
	rotate_y r;
	real radians = degrees_to_radians(angle);
	r.sin_theta = sinf(radians);
	r.cos_theta = cosf(radians);
	r.bbox = object->bounding_box;
	r.hit = rotate_y_hit;
	r.type = hittable_type_rotate_y;
	r.object = object;

	vec3 min = (vec3){ infinity, infinity, infinity };
	vec3 max = (vec3){ -infinity, -infinity, -infinity };

	for (int i = 0; i < 2; ++i)
	{
		for (int j = 0; j < 2; ++j)
		{
			for (int k = 0; k < 2; ++k)
			{
				real x = i * r.bbox.x.max + (1 - i) * r.bbox.x.min;
				real y = j * r.bbox.y.max + (1 - j) * r.bbox.y.min;
				real z = k * r.bbox.z.max + (1 - k) * r.bbox.z.min;

				real newx = r.cos_theta * x + r.sin_theta * z;
				real newz = -r.sin_theta * x + r.cos_theta * z;

				vec3 tester = { newx, y, newz };

				for (int c = 0; c < 3; c++) {
					(&min.x)[c] = fminf((&min.x)[c], (&tester.x)[c]);
					(&max.x)[c] = fmaxf((&max.x)[c], (&tester.x)[c]);
				}
			}
		}
	}

	r.bbox = aabb_from_2_vec3(min, max);

	return r;
}

u8 rotate_y_hit(const void* _this, const ray* r, interval ray_t, hit_record* rec)
{
	const rotate_y* _this_ = (rotate_y*)_this;
	// transform the ray from world space to object space
	vec3 origin = (vec3){
		(_this_->cos_theta * r->origin.x) - (_this_->sin_theta * r->origin.z),
		r->origin.y,
		(_this_->sin_theta * r->origin.x) + (_this_->cos_theta * r->origin.z)
	};

	vec3 direction = (vec3){
		(_this_->cos_theta * r->direction.x) - (_this_->sin_theta * r->direction.z),
		r->direction.y,
		(_this_->sin_theta * r->direction.x) + (_this_->cos_theta * r->direction.z)
	};

	ray rotated_r;
	rotated_r.origin = origin;
	rotated_r.direction = direction;
	rotated_r.time = r->time;

	// determine whether an intersection exists in object space
	if (!_this_->object->hit(_this_->object, &rotated_r, ray_t, rec)) { return false; }

	// transform the intersection from object space back to world space
	rec->p = (vec3){
		(_this_->cos_theta * rec->p.x) + (_this_->sin_theta * rec->p.z),
		rec->p.y,
		(-_this_->sin_theta * rec->p.x) + (_this_->cos_theta * rec->p.z)
	};

	rec->normal = (vec3){
		(_this_->cos_theta * rec->normal.x) + (_this_->sin_theta * rec->normal.z),
		rec->normal.y,
		(-_this_->sin_theta * rec->normal.x) + (_this_->cos_theta * rec->normal.z)
	};

	return true;
}