#pragma once
#include "common.h"
#include "perlin.h"
#include <octomath/vec3.h>

typedef struct
{ 
	vec3 (*value)(const void* _this, real u, real v, vec3 p);
	u8 _pad[24];
} texture;

typedef struct
{
	vec3(*value)(const void* _this, real u, real v, vec3 p);
	vec3 albedo;
	u8 _pad[12];
} solid_color;

vec3 solid_color_value(const void* _this, real u, real v, vec3 p);

typedef struct
{
	vec3(*value)(const void* _this, real u, real v, vec3 p);
	real inv_scale;
	texture* even;
	texture* odd;
} checker_texture;

vec3 checker_texture_value(const void* _this, real u, real v, vec3 p);

// todo
typedef struct
{
	u8 _pad[32];
} image_texture;

// todo

typedef struct
{
	vec3(*value)(const void* _this, real u, real v, vec3 p);
	perlin* noise;
	real scale;
	u8 _pad[12];
} noise_texture;

vec3 noise_texture_value(const void* _this, real u, real v, vec3 p);