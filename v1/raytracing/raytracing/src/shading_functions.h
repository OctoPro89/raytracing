#pragma once
#include "common.h"
#include <octomath/vec3.h>

vec3 reflect(vec3 v, vec3 n);
vec3 refract(vec3 uv, vec3 n, real etai_over_etat);
real reflectance(real cosine, real refraction_index);