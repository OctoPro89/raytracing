#include "interval.h"

interval empty = { infinity, -infinity };
interval universe = { -infinity, infinity };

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

u8 interval_contains(const interval* i, real x)
{
	return i->min <= x && x <= i->max;
}

u8 interval_surrounds(const interval* i, real x)
{
	return i->min < x && x < i->max;
}