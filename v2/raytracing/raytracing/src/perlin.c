#include "perlin.h"
#include "helper_functions.h"

static void permute(i32* p, i32 n)
{
	for (i32 i = n - 1; i > 0; --i)
	{
		i32 target = random_i32();
		i32 tmp = p[i];
		p[i] = p[target];
		p[target] = tmp;
	}
}

static void perlin_generate_perm(i32* p)
{
	for (i32 i = 0; i < point_count; ++i)
	{
		p[i] = i;
	}

	permute(p, point_count);
}

static real perlin_interp(const vec3 c[2][2][2], real u, real v, real w)
{
	real uu = u * u * (3.0f - 2.0f * u);
	real vv = v * v * (3.0f - 2.0f * v);
	real ww = w * w * (3.0f - 2.0f * w);
	real accum = 0.0;

	for (int i = 0; i < 2; i++)
	{
		for (int j = 0; j < 2; j++)
		{
			for (int k = 0; k < 2; k++)
			{
				vec3 weight_v = { u - i, v - j, w - k };
				accum += (i * uu + (1.0f - i) * (1.0f - uu))
					* (j * vv + (1.0f - j) * (1.0f - vv))
					* (k * ww + (1.0f - k) * (1.0f - ww))
					* vec3_dot(c[i][j][k], weight_v);
			}
		}
	}

	return accum;
}

perlin perlin_create()
{
	perlin p = { 0 };

	for (u32 i = 0; i < point_count; ++i)
	{
		p.randvec[i] = vec3_normalize(random_vec3_in_range(-1.0f, 1.0f));
	}

	perlin_generate_perm(&p.perm_x[0]);
	perlin_generate_perm(&p.perm_y[0]);
	perlin_generate_perm(&p.perm_z[0]);

	return p;
}

real perlin_noise(const perlin* n, vec3 p)
{
	real u = p.x - floorf(p.x);
	real v = p.y - floorf(p.y);
	real w = p.z - floorf(p.z);

	i32 i = (int)(floorf(p.x));
	i32 j = (int)(floorf(p.y));
	i32 k = (int)(floorf(p.z));
	vec3 c[2][2][2] = { 0 };

	for (int di = 0; di < 2; di++)
	{
		for (int dj = 0; dj < 2; dj++)
		{
			for (int dk = 0; dk < 2; dk++)
			{
				c[di][dj][dk] = n->randvec[
					n->perm_x[(i + di) & 255] ^
					n->perm_y[(j + dj) & 255] ^
					n->perm_z[(k + dk) & 255]
				];
			}
		}
	}

	return perlin_interp(c, u, v, w);
}

real perlin_turbulence(const perlin* n, vec3 p, i32 depth)
{
	real accum = 0.0f;
	vec3 temp_p = p;
	real weight = 1.0f;

	for (i32 i = 0; i < depth; i++) {
		accum += weight * perlin_noise(n, temp_p);
		weight *= 0.5;
		temp_p = vec3_multiply_scalar(temp_p, 2.0f);
	}

	return fabsf(accum);
}
