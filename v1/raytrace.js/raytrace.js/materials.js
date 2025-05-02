class lambertian
{
    constructor(a)
    {
        this.albedo = a;
    }

    scatter(r_in, rec)
    {
        let target = vec3_add(rec.p, vec3_add(rec.normal, random_in_unit_sphere()));
        let s = new ray(rec.p, vec3_subtract(target, rec.p));

        return {
            result: true,
            scattered: s,
            attenuation: this.albedo
        };
    }

    serialize() {
        return {
            type: "lambertian",
            albedo: this.albedo.serialize()
        };
    }

    static deserialize(obj) {
        return new lambertian(vec3.deserialize(obj.albedo));
    }
}

class metal
{
    constructor(a, f)
    {
        this.albedo = a;
        if (f < 1)
        {
            this.fuzz = f;
        }
        else
        {
            this.fuzz = 1;
        }
    }

    scatter(r_in, rec)
    {
        let reflected = reflect(vec3_normalize(r_in.direction()), rec.normal);
        let v = vec3_add(reflected, vec3_multiply_scalar(random_in_unit_sphere(), this.fuzz));
        let s = new ray(rec.p, v);

        return {
            result: (vec3_dot(s.direction(), rec.normal) > 0),
            scattered: s,
            attenuation: this.albedo
        };   
    }

    serialize() {
        return {
            type: "metal",
            albedo: this.albedo.serialize(),
            fuzz: this.fuzz
        };
    }

    static deserialize(obj) {
        return new metal(vec3.deserialize(obj.albedo), obj.fuzz);
    }
}

class dielectric
{
    constructor(ri)
    {
        this.ref_idx = ri;
    }

    scatter(r_in, rec)
    {
        let outward_normal = new vec3(0.0, 0.0, 0.0);
        let reflected = reflect(r_in.direction(), rec.normal);
        let ni_over_nt = 0.0;
        let refracted = new vec3(0.0, 0.0, 0.0);
        let reflect_prob = 0.0;
        let cosine = 0.0;
        let s = null;

        if (vec3_dot(r_in.direction(), rec.normal) > 0)
        {
            outward_normal = vec3_negate(rec.normal);
            ni_over_nt = this.ref_idx;
            cosine = this.ref_idx * vec3_dot(r_in.direction(), rec.normal) / vec3_magnitude(r_in.direction());
        }
        else
        {
            outward_normal = rec.normal;
            ni_over_nt = 1.0 / this.ref_idx;
            cosine = -vec3_dot(r_in.direction(), rec.normal) / vec3_magnitude(r_in.direction());
        }

        let ret_val = refract(r_in.direction(), outward_normal, ni_over_nt, refracted);

        if (ret_val.result)
        {
            refracted = ret_val.refracted;

            reflect_prob = schlick(cosine, this.ref_idx);
        }
        else
        {
            reflect_prob = 1.0;
        }

        if (Math.random() < reflect_prob)
        {
            s = new ray(rec.p, reflected);
        }
        else
        {
            s = new ray(rec.p, refracted);
        }

        return {
            result: true,
            scattered: s,
            attenuation: new vec3(1.0, 1.0, 1.0)
        }
    }

    serialize() {
        return {
            type: "dielectric",
            ref_idx: this.ref_idx
        };
    }

    static deserialize(obj) {
        return new dielectric(obj.ref_idx);
    }
}

function deserialize_material(obj) {
    switch (obj.type) {
        case "lambertian": return lambertian.deserialize(obj);
        case "metal": return metal.deserialize(obj);
        case "dielectric": return dielectric.deserialize(obj);
        default: throw new Error("Unknown material type: " + obj.type);
    }
}