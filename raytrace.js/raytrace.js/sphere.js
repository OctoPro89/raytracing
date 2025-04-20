class sphere
{
    constructor(cen, r, mat_ptr)
    {
        this.center = cen;
        this.radius = r;
        this.mat_ptr = mat_ptr;
    }

    hit(r, t_min, t_max)
    {
        let rec = new hit_record();
        rec.mat_ptr = this.mat_ptr;

        let oc = vec3_subtract(r.origin(), this.center);
        let a = vec3_dot(r.direction(), r.direction());
        let b = vec3_dot(oc, r.direction());
        let c = vec3_dot(oc, oc) - this.radius * this.radius;
        let discriminant = b * b - a * c;
        if (discriminant > 0)
        {
            let temp = (-b - Math.sqrt(b * b - a * c)) / a;
            if (temp < t_max && temp > t_min)
            {
                rec.t = temp;
                rec.p = r.point_at_parameter(rec.t);
                rec.normal = vec3_divide_scalar(vec3_subtract(rec.p, this.center), this.radius);
                return { record: rec, result: true };
            }
            
            temp = (-b + Math.sqrt(b * b - a * c)) / a;
            if (temp < t_max && temp > t_min)
            {
                rec.t = temp;
                rec.p = r.point_at_parameter(rec.t);
                rec.normal = vec3_divide_scalar(vec3_subtract(rec.p, this.center), this.radius);
                return { record: rec, result: true };
            }
        }

        return { record: rec, result: false };
    }

    serialize() {
        return {
            type: "sphere",
            center: this.center.serialize(),
            radius: this.radius,
            mat_ptr: this.mat_ptr.serialize()
        };
    }

    static deserialize(obj) {
        return new sphere(
            vec3.deserialize(obj.center),
            obj.radius,
            deserialize_material(obj.mat_ptr)
        );
    }
}

function random_in_unit_sphere()
{
    let p = new vec3(0.0, 0.0, 0.0);
    do
    {
        let v1 = vec3_multiply_scalar(new vec3(Math.random(), Math.random(), Math.random()), 2.0);
        p = vec3_subtract(v1, new vec3(1, 1, 1));
    } while (vec3_magnitude_sq(p) >= 1.0);

    return p;
}