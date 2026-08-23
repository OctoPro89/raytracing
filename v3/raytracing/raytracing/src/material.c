#include "material.h"
#include "helper_functions.h"
#include "shading_functions.h"

u8 lambertian_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered)
{
	const lambertian* _this_ = (const lambertian*)_this;
	vec3 scatter_direction = vec3_add(rec->normal, random_unit_vector());

	// catch degenerate scatter direction
	if (vec3_near_zero(scatter_direction)) { scatter_direction = rec->normal; }

	*scattered = (ray){ rec->p, scatter_direction, r_in->time };
	*attenuation = _this_->albedo;
	return true;
}

textured_lambertian textured_lambertian_create_checker(real scale, vec3 color1, vec3 color2, solid_color* stack_c1, solid_color* stack_c2, checker_texture* stack_checker_tex)
{
	*stack_c1 = (solid_color) { solid_color_value, color1 };
	*stack_c2 = (solid_color) { solid_color_value, color2 };
	*stack_checker_tex = (checker_texture) { checker_texture_value, 1.0f / scale, (texture*)stack_c1, (texture*)stack_c2 };
	return (textured_lambertian) { textured_lambertian_scatter, NULL, material_type_textured_lambertian, (texture*)stack_checker_tex };
}

u8 textured_lambertian_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered)
{
	const textured_lambertian* _this_ = (const textured_lambertian*)_this;
	vec3 scatter_direction = vec3_add(rec->normal, random_unit_vector());

	// catch degenerate scatter direction
	if (vec3_near_zero(scatter_direction)) { scatter_direction = rec->normal; }

	*scattered = (ray){ rec->p, scatter_direction, r_in->time };
	*attenuation = _this_->tex->value(_this_->tex, rec->u, rec->v, rec->p);
	return true;
}

u8 metal_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered)
{
	const metal* _this_ = (const metal*)_this;
	vec3 reflected = reflect(r_in->direction, rec->normal);
	reflected = vec3_add(vec3_normalize(reflected), vec3_multiply_scalar(random_unit_vector(), _this_->fuzz));
	*scattered = (ray){ rec->p, reflected, r_in->time };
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

	*scattered = (ray){ rec->p, direction, r_in->time };
	return true;
}

vec3 diffuse_light_emitted(const void* _this, real u, real v, vec3 p)
{
	return ((diffuse_light*)_this)->tex->value(((diffuse_light*)_this)->tex, u, v, p);
}

u8 isotropic_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered)
{
	const isotropic* _this_ = (isotropic*)_this;
	*scattered = (ray){ rec->p, random_unit_vector(), r_in->time };
	*attenuation = _this_->tex->value(_this_->tex, rec->u, rec->v, rec->p);
	return true;
}