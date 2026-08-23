#include "constant_medium.h"
#include "helper_functions.h"
#include <string.h>

void constant_medium_from_texture(constant_medium* out, hittable_base* boundary, real density, texture* tex)
{
	out->boundary = boundary;
	out->neg_inv_density = -1.0f / density;
	out->iso.type = material_type_isotropic;
	out->iso.tex = tex;
	out->iso.tex->value = solid_color_value;
	out->iso.scatter = isotropic_scatter;
	out->iso.emitted = NULL;
	out->phase_function = (material_base*)&out->iso;
	out->type = hittable_type_constant_medium;
	out->hit = constant_medium_hit;
	out->bounding_box = out->boundary->bounding_box;
}

void constant_medium_from_color(constant_medium* out, hittable_base* boundary, real density, vec3 albedo)
{
	out->boundary = boundary;
	out->neg_inv_density = -1.0f / density;
	out->sc.albedo = albedo;
	out->iso.type = material_type_isotropic;
	out->iso.tex = (texture*)&out->sc;
	out->iso.tex->value = solid_color_value;
	out->iso.scatter = isotropic_scatter;
	out->iso.emitted = NULL;
	out->phase_function = (material_base*)&out->iso;
	out->type = hittable_type_constant_medium;
	out->hit = constant_medium_hit;
	out->bounding_box = out->boundary->bounding_box;
}

u8 constant_medium_hit(const void* _this, const ray* r, interval ray_t, hit_record* rec)
{
	constant_medium* _this_ = (constant_medium*)_this;
	hit_record rec1, rec2;
	memset(&rec1, 0, sizeof(hit_record));
	memset(&rec2, 0, sizeof(hit_record));

	if (!_this_->boundary->hit(_this_->boundary, r, interval_universe, &rec1)) { return false; }
	if (!_this_->boundary->hit(_this_->boundary, r, (interval){ rec1.t + 0.0001f, infinity }, &rec2)) { return false; }


	if (rec1.t < ray_t.min) rec1.t = ray_t.min;
	if (rec2.t > ray_t.max) rec2.t = ray_t.max;

	if (rec1.t >= rec2.t)
		return false;

	if (rec1.t < 0)
		rec1.t = 0;

	real ray_length = vec3_magnitude(r->direction);
	real distance_inside_boundary = (rec2.t - rec1.t) * ray_length;
	real hit_distance = _this_->neg_inv_density * logf(random_real());

	if (hit_distance > distance_inside_boundary)
		return false;

	rec->t = rec1.t + hit_distance / ray_length;
	rec->p = ray_at(r, rec->t);

	rec->normal = (vec3){ 1.0f, 0.0f, 0.0f };  // arbitrary
	rec->front_face = true;					   // also arbitrary
	rec->mat = _this_->phase_function;

	return true;
}