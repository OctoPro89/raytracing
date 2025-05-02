#include "hittable.h"

#include <stdlib.h>
#include <memory.h>

void hit_record_set_face_normal(hit_record* rec, const ray* r, vec3 outward_normal)
{
	// outward_normal is assumed to have unit length
	rec->front_face = vec3_dot(r->direction, outward_normal) < 0.0f;
	rec->normal = rec->front_face ? outward_normal : vec3_negate(outward_normal);
}