#pragma once
#include "common.h"

typedef struct
{
	real min, max;
} interval;

real interval_size(const interval* i);
real interval_clamp(const interval* i, real x);
u8 interval_contains(const interval* i, real x);
u8 interval_surrounds(const interval* i, real x);
interval interval_expand(const interval* i, real delta);
interval interval_enclose(const interval* a, const interval* b);

#define interval_empty (interval) { infinity, -infinity }
#define interval_universe (interval) { -infinity, infinity }