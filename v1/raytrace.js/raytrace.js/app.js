const canvas = document.getElementById('screen');
const ctx = canvas.getContext('2d');

async function drawPPM(ppmData) {
    // Parse the PPM data
    const lines = ppmData.split('\n');
    const type = lines[0];
    const [width, height] = lines[1].split(' ').map(Number);
    const maxColorValue = parseInt(lines[2]);
    const pixels = lines.slice(3).join('\n').split(/\s+/).map(Number);

    // Set canvas dimensions
    canvas.width = width;
    canvas.height = height;

    // Create an ImageData object to store pixel data
    const imageData = ctx.createImageData(width, height);

    // Populate the ImageData with pixel data from the PPM file
    let dataIndex = 0;
    for (let i = 0; i < pixels.length; i += 3) {
        imageData.data[dataIndex++] = pixels[i];     // R
        imageData.data[dataIndex++] = pixels[i + 1]; // G
        imageData.data[dataIndex++] = pixels[i + 2]; // B
        imageData.data[dataIndex++] = 255;           // A
    }
    // Draw the ImageData onto the canvas
    ctx.putImageData(imageData, 0, 0);
}

function put_pixel(x, y, r, g, b)
{
    ctx.fillStyle = `rgb(${r},${g},${b})`;
    ctx.fillRect(x, y, 1, 1);
}

function random_scene()
{
    let list = [];
    list.push(new sphere(new vec3(0, -1000, 0), 1000, new lambertian(new vec3(0.5, 0.5, 0.5))));

    for (let a = -11; a < 11; ++a)
    {
        for (let b = -11; b < 11; ++b)
        {
            let choose_mat = Math.random();
            let center = new vec3(a + 0.9 * Math.random(), 0.2, b + 0.9 * Math.random());
            if ((vec3_magnitude(vec3_subtract(center, new vec3(4, 0.2, 0)))) > 0.9)
            {
                if (choose_mat < 0.8) // diffuse
                {
                    list.push(new sphere(center, 0.2,
                        new lambertian(
                            new vec3(
                                Math.random() * Math.random(),
                                Math.random() * Math.random(),
                                Math.random() * Math.random()))));
                }
                else if (choose_mat < 0.95) // metal
                {
                    list.push(new sphere(center, 0.2,
                        new metal(
                            new vec3(
                                0.5 * (1 + Math.random()),
                                0.5 * (1 + Math.random()),
                                0.5 * Math.random()),
                                0.5 * Math.random())));
                }
                else // glass
                {
                    list.push(new sphere(center, 0.2,
                        new dielectric(1.5)));
                }
            }
        }
    }

    list.push(new sphere(new vec3(0, 1, 0), 1.0, new dielectric(1.5)));
    list.push(new sphere(new vec3(-4, 1, 0), 1.0, new lambertian(new vec3(0.4, 0.2, 0.1))));
    list.push(new sphere(new vec3(4, 1, 0), 1.0, new metal(new vec3(0.7, 0.6, 0.5), 0.0)));

    return new hittable_list(list, list.length);
}

function log(msg)
{
    const e = document.createElement("h4");
    e.textContent = msg;
    document.getElementById("console").appendChild(e);
}

function hit_sphere(center, radius, r)
{
    let oc = vec3_subtract(r.origin(), center);
    let a = vec3_dot(r.direction(), r.direction());
    let b = vec3_dot(oc, r.direction()) * 2.0;
    let c = vec3_dot(oc, oc) - radius * radius;
    let discriminant = b * b - 4 * a * c;
    if (discriminant < 0)
    {
        return -1.0;
    }
    else
    {
        return (-b - Math.sqrt(discriminant)) / (2.0 * a);
    }
}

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

function sleep(ms)
{
    return new Promise(resolve => setTimeout(resolve, ms));
}

function setup_canvas(w, h)
{
    canvas.width = w;
    canvas.height = h;
    ctx.imageSmoothingEnabled = false;
}


async function main()
{
    let nx = 200; // image width
    let ny = 100; // image height
    let ns = 100; // multisampling
    let ppm = "P3\n" + nx + " " + ny + "\n255\n";

    setup_canvas(nx, ny);

    log(`Rendering using CPU (CPU Single-Threaded)`);

    // let h_list = [];
    // h_list.push(new sphere(new vec3(0, 0, -1), 0.5, new lambertian(new vec3(0.8, 0.3, 0.3))));
    // h_list.push(new sphere(new vec3(0, -100.5, -1), 100, new lambertian(new vec3(0.8, 0.8, 0.0))));
    // h_list.push(new sphere(new vec3(1, 0, -1), 0.5, new metal(new vec3(0.8, 0.6, 0.2), 1.0)));
    // h_list.push(new sphere(new vec3(-1, 0, -1), 0.5, new dielectric(1.5)));
    // h_list.push(new sphere(new vec3(-1, 0, -1), -0.45, new dielectric(1.5)));

    let world = random_scene();//new hittable_list(h_list, h_list.length);

    let lookfrom = new vec3(13, 2, 3);
    let lookat = new vec3(0, 0, 0);
    let dist_to_focus = vec3_magnitude(vec3_subtract(lookfrom, lookat));
    let aperture = 0.0;
        
    let cam = new camera(lookfrom, lookat, new vec3(0, 1, 0), 50, nx / ny, aperture, dist_to_focus);

    for (let j = ny - 1; j >= 0; --j) // columns
    {
        for (let i = 0; i < nx; ++i) // rows
        {
            let col = new vec3(0, 0, 0);

            for (let s = 0; s < ns; ++s)
            {
                let u = (i + Math.random())  / nx;
                let v = (j + Math.random())  / ny;

                let r = cam.get_ray(u, v);
                let p = null; 
                r.point_at_parameter(2.0, p);
                col = vec3_add(col, color(r, world, 0));
            }

            col = vec3_divide_scalar(col, ns);
            col = new vec3(Math.sqrt(col.x), Math.sqrt(col.y), Math.sqrt(col.z));
            let ir = Math.floor(255.99 * col.x);
            let ig = Math.floor(255.99 * col.y);
            let ib = Math.floor(255.99 * col.z);
            ppm += ir + " " + ig + " " + ib + "\n";
            
            put_pixel(i, -j + ny - 1, ir, ig, ib);
            await sleep(0);
        }
    }

    //drawPPM(ppm);
    log("Finished.");
}

async function multithreaded_main() {
    let nx = 200;
    let ny = 100;
    let ns = 100;
    setup_canvas(nx, ny);

    let num_workers = Math.min(navigator.hardwareConcurrency || 4);
    let rows_per_worker = Math.floor(ny / num_workers);
    let workers = [];
    let completed = 0;

    log(`Rendering using ${num_workers} JS Worker Threads (CPU Multithreaded).`);
    log(`Starting Render.`);

    let ppm = "P3\n" + nx + " " + ny + "\n255\n";

    const lookfrom = new vec3(13, 2, 3);
    const lookat = new vec3(0, 0, 0);
    const dist_to_focus = vec3_magnitude(vec3_subtract(lookfrom, lookat));
    const aperture = 0.0;
    const cam = new camera(lookfrom, lookat, new vec3(0, 1, 0), 50, nx / ny, aperture, dist_to_focus);

    const world = random_scene();

    const start_time = performance.now(); // Start timer

    for (let i = 0; i < num_workers; i++) {
        const worker = new Worker("ray_worker.js");
        workers.push(worker);

        const start_y = i * rows_per_worker;
        const end_y = (i === num_workers - 1) ? ny : start_y + rows_per_worker;

        worker.postMessage({
            nx,
            ny,
            ns,
            start_y,
            end_y,
            cam: cam.serialize(),       // serialize camera
            world: world.serialize()    // serialize world
        });

        worker.onmessage = (e) => {
            const pixels = e.data.pixels;
            ppm += e.data.ppm;

            for (let p of pixels) {
                put_pixel(p.x, p.y, p.r, p.g, p.b);
            }

            completed++;
            if (completed === num_workers) {
                const end_time = performance.now(); // End timer
                const render_time = (end_time - start_time) / 1000; // Convert to seconds
                log(`Render completed in ${render_time.toFixed(2)} seconds.`);
            }
        };
    }
}

window.onload = (e) => {
    main(); //multithreaded_main();
}

window.onerror = (e) => { log(e); }