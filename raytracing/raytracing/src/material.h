#pragma once
#include "common.h"
#include "hittable.h"

typedef enum
{
	material_type_lambertian = 0,
	material_type_metal = 1,
	material_type_dielectric = 2
} material_type;

typedef struct
{
	u8 (*scatter)(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);
	material_type type;
	real _pad[4];
} material_base;

typedef struct
{
	u8(*scatter)(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);
	material_type type;
	vec3 albedo;
	real _pad[1];
} lambertian;

u8 lambertian_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);

typedef struct
{
	u8(*scatter)(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);
	material_type type;
	vec3 albedo;
	real fuzz;
} metal;

u8 metal_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);

typedef struct
{
	u8(*scatter)(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);
	material_type type;
	real refraction_index;
	real _pad[3];
} dielectric;

u8 dielectric_scatter(const void* _this, const ray* r_in, const hit_record* rec, vec3* attenuation, ray* scattered);