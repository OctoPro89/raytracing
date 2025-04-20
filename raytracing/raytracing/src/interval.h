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

extern interval empty;
extern interval universe;