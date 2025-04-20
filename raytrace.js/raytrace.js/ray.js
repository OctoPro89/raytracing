class ray
{
    constructor(a, b)
    {
        this.a = a;
        this.b = b;
    }

    origin()
    {
        return this.a;
    }

    direction()
    {
        return this.b;
    }

    point_at_parameter(t)
    {
        return vec3_add(this.a, vec3_multiply_scalar(this.b, t));
    }
}