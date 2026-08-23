#pragma once
#include "common.h"
#include "hittable.h"
#include "texture.h"

typedef enum
{
	material_type_lambertian = 0,
	material_type_textured_lambertian = 1,
	material_type_metal = 2,
	material_type_dielectric = 3,
	material_type_diffuse_light = 4,
	material_type_isotropic = 5,
} material_type;

typedef struct
{
	u8 (*scatter)(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);
	vec3(*emitted)(const void* _this, real u, real v, vec3 p);
	material_type type;
	real _pad[4];
} material_base;

typedef struct
{
	u8(*scatter)(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);
	vec3(*emitted)(const void* _this, real u, real v, vec3 p);
	material_type type;
	vec3 albedo;
	real _pad[1];
} lambertian;

u8 lambertian_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);

typedef struct
{
	u8(*scatter)(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);
	vec3(*emitted)(const void* _this, real u, real v, vec3 p);
	material_type type;
	texture* tex;
	real _pad[2];
} textured_lambertian;

textured_lambertian textured_lambertian_create_checker(real scale, vec3 color1, vec3 color2, solid_color* stack_c1, solid_color* stack_c2, checker_texture* stack_checker_tex);
u8 textured_lambertian_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);

typedef struct
{
	u8(*scatter)(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);
	vec3(*emitted)(const void* _this, real u, real v, vec3 p);
	material_type type;
	vec3 albedo;
	real fuzz;
} metal;

u8 metal_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);

typedef struct
{
	u8(*scatter)(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);
	vec3(*emitted)(const void* _this, real u, real v, vec3 p);
	material_type type;
	real refraction_index;
	real _pad[3];
} dielectric;

u8 dielectric_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);

typedef struct
{
	u8(*scatter)(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);
	vec3(*emitted)(const void* _this, real u, real v, vec3 p);
	material_type type;
	texture* tex;
	real _pad[2];
} diffuse_light;

vec3 diffuse_light_emitted(const void* _this, real u, real v, vec3 p);

typedef struct
{
	u8(*scatter)(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);
	vec3(*emitted)(const void* _this, real u, real v, vec3 p);
	material_type type;
	texture* tex;
	real _pad[2];
} isotropic;

u8 isotropic_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);