function reflect(v, n)
{
    let d = vec3_dot(v, n);
    let d2 = 2 * d;
    let d2n = vec3_multiply_scalar(n, d2);
    return vec3_subtract(v, d2n);
}

function refract(v, n, ni_over_nt, in_r)
{
    let uv = vec3_normalize(v);
    let dt = vec3_dot(uv, n);
    let discriminant = 1.0 - ni_over_nt * ni_over_nt * (1 - dt * dt);
    if (discriminant > 0)
    {
        let v1 = vec3_subtract(uv, vec3_multiply_scalar(n, dt));
        let v2 = vec3_multiply_scalar(v1, ni_over_nt);
        let v3 = vec3_multiply_scalar(n, Math.sqrt(discriminant));
        let r = vec3_subtract(v2, v3);
        return { result: true, refracted: r };
    }
    else
    {
        return { result: false, refracted: in_r  };
    }
}

function schlick(cosine, ref_idx)
{
    let r0 = (1 - ref_idx) / (1 + ref_idx);
    r0 = r0 * r0;
    return r0 + (1 - r0) * Math.pow((1 - cosine), 5);
}