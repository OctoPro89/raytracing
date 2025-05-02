importScripts("octomath/vec3.js", "camera.js", "hittable.js", "materials.js", "ray.js", "shading_functions.js", "sphere.js");

function color(r, world, depth)
{
    let rec = new hit_record();
    let ret_val = world.hit(r, 0.001, 999999, rec);
    if (ret_val.hit)
    {
        rec = ret_val.record;

        let s_result = rec.mat_ptr.scatter(r, rec);

        let result = s_result.result;
        let scattered = s_result.scattered;
        let attenuation = s_result.attenuation;

        if (depth < 50 && result)
        {
            return vec3_multiply(attenuation, color(scattered, world, depth + 1));
        }
        else
        {
            return new vec3(0.0, 0.0, 0.0);
        }
    }
    else
    {
        let unit_direction = vec3_normalize(r.direction());
        t = 0.5 * (unit_direction.y + 1.0);
        let v1 = vec3_multiply_scalar(new vec3(1.0, 1.0, 1.0), (1.0 - t));
        let v2 = vec3_multiply_scalar(new vec3(0.5, 0.7, 1.0), t);
        return vec3_add(v1, v2);
    }
}

onmessage = function (e) {
    const { nx, ny, ns, start_y, end_y, cam, world } = e.data;

    const c = camera.deserialize(cam);
    const scene = hittable_list.deserialize(world);

    let pixels = [];
    let ppm = "";

    for (let j = end_y - 1; j >= start_y; --j) {
        for (let i = 0; i < nx; ++i) {
            let col = new vec3(0, 0, 0);
            for (let s = 0; s < ns; ++s) {
                let u = (i + Math.random()) / nx;
                let v = (j + Math.random()) / ny;
                let r = c.get_ray(u, v);
                col = vec3_add(col, color(r, scene, 0));
            }
            col = vec3_divide_scalar(col, ns);
            col = new vec3(Math.sqrt(col.x), Math.sqrt(col.y), Math.sqrt(col.z));
            let ir = Math.floor(255.99 * col.x);
            let ig = Math.floor(255.99 * col.y);
            let ib = Math.floor(255.99 * col.z);

            ppm += ir + " " + ig + " " + ib + "\n";
            pixels.push({ x: i, y: -j + ny - 1, r: ir, g: ig, b: ib });
        }
    }

    postMessage({ pixels, ppm });
};