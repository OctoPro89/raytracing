#include "material.h"
#include "helper_functions.h"
#include "shading_functions.h"

u8 lambertian_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered)
{
	const lambertian* _this_ = (const lambertian*)_this;
	vec3 scatter_direction = vec3_add(rec->normal, random_unit_vector());

	// catch degenerate scatter direction
	if (vec3_near_zero(scatter_direction)) { scatter_direction = rec->normal; }

	*scattered = (ray){ rec->p, scatter_direction };
	*attenuation = _this_->albedo;
	return true;
}

u8 metal_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered)
{
	const metal* _this_ = (const metal*)_this;
	vec3 reflected = reflect(r_in->direction, rec->normal);
	reflected = vec3_add(vec3_normalize(reflected), vec3_multiply_scalar(random_unit_vector(), _this_->fuzz));
	*scattered = (ray){ rec->p, reflected };
	*attenuation = _this_->albedo;
	return (vec3_dot(scattered->direction, rec->normal) > 0);
}

u8 dielectric_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered)
{
	const dielectric* _this_ = (const dielectric*)_this;
	*attenuation = (vec3){ 1.0f, 1.0f, 1.0f };
	real ri = rec->front_face ? (1.0f / _this_->refraction_index) : _this_->refraction_index;

	vec3 unit_direction = vec3_normalize(r_in->direction);
	real cos_theta = fminf(vec3_dot(vec3_negate(unit_direction), rec->normal), 1.0f);
	real sin_theta = sqrtf(1.0f - cos_theta * cos_theta);

	u8 cannot_refract = ri * sin_theta > 1.0f;
	vec3 direction = { 0.0f, 0.0f, 0.0f };

	if (cannot_refract) { direction = reflect(unit_direction, rec->normal); }
	else { direction = refract(unit_direction, rec->normal, ri); }

	*scattered = (ray){ rec->p, direction };
	return true;
}