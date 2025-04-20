function random_in_unit_disk()
{
    let p = new vec3(0.0, 0.0, 0.0);
    do
    {
        p = vec3_multiply_scalar(vec3_subtract(new vec3(Math.random(), Math.random(), 0), new vec3(1, 1, 0)), 2);
    } while (vec3_dot(p, p) >= 1);

    return p;
}

class camera
{
    constructor(lookfrom, lookat, vup, vfov, aspect, aperture, focus_dist)
    {
        this.lens_radius = aperture / 2;

        let theta = vfov * Math.PI / 180;
        let half_height = Math.tan(theta / 2);
        let half_width = aspect * half_height;

        this.origin = lookfrom;
        
        this.w = vec3_normalize(vec3_subtract(lookfrom, lookat));
        this.u = vec3_normalize(vec3_cross(vup, this.w));
        this.v = vec3_cross(this.w, this.u);

        let term1 = vec3_multiply_scalar(this.u, half_width);
        term1 = vec3_multiply_scalar(term1, focus_dist);
        let term2 = vec3_multiply_scalar(this.v, half_height);
        term2 = vec3_multiply_scalar(term2, focus_dist);

        let result = vec3_subtract(this.origin, term1);
        result = vec3_subtract(result, term2);

        this.lower_left_corner = vec3_subtract(result, vec3_multiply_scalar(this.w, focus_dist));

        term1 = vec3_multiply_scalar(vec3_multiply_scalar(this.u, half_width), 2);
        term2 = vec3_multiply_scalar(vec3_multiply_scalar(this.v, half_height), 2);

        this.horizontal = vec3_multiply_scalar(term1, focus_dist);
        this.vertical = vec3_multiply_scalar(term2, focus_dist);
    }

    get_ray(s, t)
    {
        let rd = vec3_multiply_scalar(random_in_unit_disk(), this.lens_radius);
        let offset = vec3_add(vec3_multiply_scalar(this.u, rd.x), vec3_multiply_scalar(this.v, rd.y));

        let uh = vec3_multiply_scalar(this.horizontal, s);
        let lv = vec3_multiply_scalar(this.vertical, t);
        let uh_lv = vec3_add(uh, lv);
        let uv_lv_sub_o = vec3_subtract(uh_lv, this.origin);
        uv_lv_sub_o = vec3_subtract(uv_lv_sub_o, offset);
        return new ray(vec3_add(this.origin, offset), vec3_add(this.lower_left_corner, uv_lv_sub_o));
    }

    
    serialize() {
        return {
            origin: this.origin.serialize(),
            lower_left_corner: this.lower_left_corner.serialize(),
            horizontal: this.horizontal.serialize(),
            vertical: this.vertical.serialize(),
            u: this.u.serialize(),
            v: this.v.serialize(),
            w: this.w.serialize(),
            lens_radius: this.lens_radius
        };
    }

    static deserialize(obj) {
        let cam = new camera(new vec3(0,0,0), new vec3(0,0,0), new vec3(0,1,0), 50, 2, 0.0, 1.0);
        cam.origin = vec3.deserialize(obj.origin);
        cam.lower_left_corner = vec3.deserialize(obj.lower_left_corner);
        cam.horizontal = vec3.deserialize(obj.horizontal);
        cam.vertical = vec3.deserialize(obj.vertical);
        cam.u = vec3.deserialize(obj.u);
        cam.v = vec3.deserialize(obj.v);
        cam.w = vec3.deserialize(obj.w);
        cam.lens_radius = obj.lens_radius;
        return cam;
    }
}