#include "interval.h"

real interval_size(const interval* i)
{
	return i->max - i->min;
}

real interval_clamp(const interval* i, real x)
{
	if (x < i->min) { return i->min; }
	if (x > i->max) { return i->max; }

	return x;
}

interval interval_expand(const interval* i, real delta)
{
	real padding = delta / 2.0f;
	return (interval) { i->min - padding, i->max + padding };
}

u8 interval_contains(const interval* i, real x)
{
	return i->min <= x && x <= i->max;
}

u8 interval_surrounds(const interval* i, real x)
{
	return i->min < x && x < i->max;
}

interval interval_enclose(const interval* a, const interval* b)
{
	interval out = { 0 };
	out.min = a->min <= b->min ? a->min : b->min;
	out.max = a->max >= b->max ? a->max : b->max;
	return out;
}