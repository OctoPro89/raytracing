// TODO: fix crappy ownerships and memory

#include "window.h"

#include <glad/glad.h>

#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <float.h>

#include <octomath/octomath.h>

#include <crtdbg.h>

#include "ray.h"
#include "sphere.h"
#include "quad.h"
#include "hittable_list.h"
#include "camera.h"
#include "bvh_node.h"
#include "helper_functions.h"
#include "constant_medium.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

GLuint compile_shader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char log[512];
        glGetShaderInfoLog(shader, 512, NULL, log);
        printf("Shader Error: %s\n", log);
    }
    return shader;
}

GLuint create_shader_program(const char* vert_src, const char* frag_src) {
    GLuint vert = compile_shader(GL_VERTEX_SHADER, vert_src);
    GLuint frag = compile_shader(GL_FRAGMENT_SHADER, frag_src);
    GLuint program = glCreateProgram();
    glAttachShader(program, vert);
    glAttachShader(program, frag);
    glLinkProgram(program);
    glDeleteShader(vert);
    glDeleteShader(frag);
    return program;
}

void box(hittable_list* sides, vec3 a, vec3 b, material_base* mat)
{
    vec3 min = {
        fminf(a.x, b.x),
        fminf(a.y, b.y),
        fminf(a.z, b.z)
    };

    vec3 max = {
        fmaxf(a.x, b.x),
        fmaxf(a.y, b.y),
        fmaxf(a.z, b.z)
    };

    vec3 dx = {
        max.x - min.x,
        0.0f,
        0.0f
    };

    vec3 dy = {
        0.0f,
        max.y - min.y,
        0.0f
    };

    vec3 dz = {
        0.0f,
        0.0f,
        max.z - min.z
    };

    quad q[6];

    // Front
    q[0] = quad_create(
        (vec3) {
        min.x, min.y, max.z
    },
        dx,
        dy,
        mat
    );

    // Right
    q[1] = quad_create(
        (vec3) {
        max.x, min.y, max.z
    },
        (vec3) {
        -dz.x,
            -dz.y,
            -dz.z
    },
        dy,
        mat
    );

    // Back
    q[2] = quad_create(
        (vec3) {
        max.x, min.y, min.z
    },
        (vec3) {
        -dx.x,
            -dx.y,
            -dx.z
    },
        dy,
        mat
    );

    // Left
    q[3] = quad_create(
        (vec3) {
        min.x, min.y, min.z
    },
        dz,
        dy,
        mat
    );

    // Top
    q[4] = quad_create(
        (vec3) {
        min.x, max.y, max.z
    },
        dx,
        (vec3) {
        -dz.x,
            -dz.y,
            -dz.z
    },
        mat
    );

    // Bottom
    q[5] = quad_create(
        (vec3) {
        min.x, min.y, min.z
    },
        dx,
        dz,
        mat
    );

    for (u64 i = 0; i < 6; ++i)
    {
        hittable_list_add(sides, (hittable_base*)&q[i]);
    }
}

quad* box_sides(vec3 a, vec3 b, material_base* mat)
{
    vec3 min = {
        fminf(a.x, b.x),
        fminf(a.y, b.y),
        fminf(a.z, b.z)
    };

    vec3 max = {
        fmaxf(a.x, b.x),
        fmaxf(a.y, b.y),
        fmaxf(a.z, b.z)
    };

    vec3 dx = {
        max.x - min.x,
        0.0f,
        0.0f
    };

    vec3 dy = {
        0.0f,
        max.y - min.y,
        0.0f
    };

    vec3 dz = {
        0.0f,
        0.0f,
        max.z - min.z
    };

    quad* q = malloc(sizeof(quad) * 6);

    // Front
    q[0] = quad_create(
        (vec3) {
        min.x, min.y, max.z
    },
        dx,
        dy,
        mat
    );

    // Right
    q[1] = quad_create(
        (vec3) {
        max.x, min.y, max.z
    },
        (vec3) {
        -dz.x,
            -dz.y,
            -dz.z
    },
        dy,
        mat
    );

    // Back
    q[2] = quad_create(
        (vec3) {
        max.x, min.y, min.z
    },
        (vec3) {
        -dx.x,
            -dx.y,
            -dx.z
    },
        dy,
        mat
    );

    // Left
    q[3] = quad_create(
        (vec3) {
        min.x, min.y, min.z
    },
        dz,
        dy,
        mat
    );

    // Top
    q[4] = quad_create(
        (vec3) {
        min.x, max.y, max.z
    },
        dx,
        (vec3) {
        -dz.x,
            -dz.y,
            -dz.z
    },
        mat
    );

    // Bottom
    q[5] = quad_create(
        (vec3) {
        min.x, min.y, min.z
    },
        dx,
        dz,
        mat
    );

    return q;
}


#define FINAL_GROUND_BOXES_PER_SIDE 20
#define FINAL_GROUND_BOX_COUNT \
    (FINAL_GROUND_BOXES_PER_SIDE * FINAL_GROUND_BOXES_PER_SIDE)

#define FINAL_GROUND_QUAD_COUNT \
    (FINAL_GROUND_BOX_COUNT * 6)

#define FINAL_SMALL_SPHERE_COUNT 1000

/*
 * Objects in the final world:
 *
 *  0: ground-box BVH
 *  1: area light
 *  2: moving orange sphere
 *  3: glass sphere
 *  4: metal sphere
 *  5: blue constant boundary
 *  6: blue constant medium
 *  7: global atmosphere
 *  8: temporary solid-color "Earth"
 *  9: Perlin sphere
 *  10: transformed 1000-sphere BVH
 */
#define FINAL_WORLD_OBJECT_COUNT 11

static void final_scene_add_box_quads(
    quad* destination,
    u64* quad_index,
    vec3 a,
    vec3 b,
    material_base* mat)
{
    quad* sides = box_sides(a, b, mat);

    memcpy(
        &destination[*quad_index],
        sides,
        sizeof(quad) * 6
    );

    *quad_index += 6;

    free(sides);
}


u8* final_scene(int image_width, int samples_per_pixel, int max_depth)
{
    /*
     * ============================================================
     * MATERIALS
     * ============================================================
     */

    lambertian ground;
    memset(&ground, 0, sizeof(ground));
    ground.scatter = lambertian_scatter;
    ground.emitted = NULL;
    ground.type = material_type_lambertian;
    ground.albedo = (vec3){ 0.48f, 0.83f, 0.53f };

    lambertian white;
    memset(&white, 0, sizeof(white));
    white.scatter = lambertian_scatter;
    white.emitted = NULL;
    white.type = material_type_lambertian;
    white.albedo = (vec3){ 0.73f, 0.73f, 0.73f };

    lambertian orange;
    memset(&orange, 0, sizeof(orange));
    orange.scatter = lambertian_scatter;
    orange.emitted = NULL;
    orange.type = material_type_lambertian;
    orange.albedo = (vec3){ 0.7f, 0.3f, 0.1f };

    dielectric glass;
    memset(&glass, 0, sizeof(glass));
    glass.scatter = dielectric_scatter;
    glass.emitted = NULL;
    glass.type = material_type_dielectric;
    glass.refraction_index = 1.5f;

    metal metal_mat;
    memset(&metal_mat, 0, sizeof(metal_mat));
    metal_mat.scatter = metal_scatter;
    metal_mat.emitted = NULL;
    metal_mat.type = material_type_metal;
    metal_mat.albedo = (vec3){ 0.8f, 0.8f, 0.9f };
    metal_mat.fuzz = 1.0f;

    solid_color light_color;
    memset(&light_color, 0, sizeof(light_color));
    light_color.value = solid_color_value;
    light_color.albedo = (vec3){ 7.0f, 7.0f, 7.0f };

    diffuse_light light;
    memset(&light, 0, sizeof(light));
    light.scatter = NULL;
    light.emitted = diffuse_light_emitted;
    light.type = material_type_diffuse_light;
    light.tex = (texture*)&light_color;

    lambertian earth_placeholder;
    memset(&earth_placeholder, 0, sizeof(earth_placeholder));
    earth_placeholder.scatter = lambertian_scatter;
    earth_placeholder.emitted = NULL;
    earth_placeholder.type = material_type_lambertian;
    earth_placeholder.albedo = (vec3){ 0.2f, 0.4f, 0.8f };

    perlin noise = perlin_create();

    noise_texture pertext;
    memset(&pertext, 0, sizeof(pertext));
    pertext.value = noise_texture_value;
    pertext.noise = &noise;
    pertext.scale = 0.2f;

    textured_lambertian perlin_material;
    memset(&perlin_material, 0, sizeof(perlin_material));
    perlin_material.scatter = textured_lambertian_scatter;
    perlin_material.emitted = NULL;
    perlin_material.type = material_type_textured_lambertian;
    perlin_material.tex = (texture*)&pertext;


    /*
     * ============================================================
     * GROUND
     * ============================================================
     */

    quad* ground_quads =
        malloc(sizeof(quad) * FINAL_GROUND_QUAD_COUNT);

    if (!ground_quads)
    {
        fprintf(stderr, "Failed to allocate ground quads.\n");
        return NULL;
    }

    u64 ground_quad_index = 0;

    for (int i = 0; i < FINAL_GROUND_BOXES_PER_SIDE; ++i)
    {
        for (int j = 0; j < FINAL_GROUND_BOXES_PER_SIDE; ++j)
        {
            real w = 100.0f;

            real x0 = -1000.0f + (real)i * w;
            real z0 = -1000.0f + (real)j * w;

            real x1 = x0 + w;
            real y1 = random_real_in_range(1.0f, 101.0f);
            real z1 = z0 + w;

            final_scene_add_box_quads(
                ground_quads,
                &ground_quad_index,
                (vec3) {
                x0, 0.0f, z0
            },
                (vec3) {
                x1, y1, z1
            },
                (material_base*)&ground
            );
        }
    }

    hittable_base** ground_ptrs =
        malloc(sizeof(hittable_base*) * FINAL_GROUND_QUAD_COUNT);

    if (!ground_ptrs)
    {
        fprintf(stderr, "Failed to allocate ground BVH pointers.\n");
        free(ground_quads);
        return NULL;
    }

    for (u64 i = 0; i < FINAL_GROUND_QUAD_COUNT; ++i)
    {
        ground_ptrs[i] = (hittable_base*)&ground_quads[i];
    }

    bvh_node* ground_bvh =
        bvh_node_create(
            ground_ptrs,
            0,
            FINAL_GROUND_QUAD_COUNT
        );

    free(ground_ptrs);

    if (!ground_bvh)
    {
        fprintf(stderr, "Failed to create ground BVH.\n");
        free(ground_quads);
        return NULL;
    }


    /*
     * ============================================================
     * SMOKE BOX #1
     * ============================================================
     */

    quad* smoke_box1_quads =
        box_sides(
            (vec3) {
        0.0f, 0.0f, 0.0f
    },
            (vec3) {
        165.0f, 330.0f, 165.0f
    },
            (material_base*)&white
        );

    if (!smoke_box1_quads)
    {
        fprintf(stderr, "Failed to allocate smoke box #1.\n");

        bvh_node_destroy(ground_bvh);
        free(ground_quads);

        return NULL;
    }

    hittable_base* smoke_box1_ptrs[6];

    for (int i = 0; i < 6; ++i)
    {
        smoke_box1_ptrs[i] =
            (hittable_base*)&smoke_box1_quads[i];
    }

    bvh_node* smoke_box1_bvh =
        bvh_node_create(smoke_box1_ptrs, 0, 6);

    if (!smoke_box1_bvh)
    {
        fprintf(stderr, "Failed to create smoke box #1 BVH.\n");

        free(smoke_box1_quads);
        bvh_node_destroy(ground_bvh);
        free(ground_quads);

        return NULL;
    }

    rotate_y smoke_box1_rotate =
        rotate_y_create(
            (hittable_base*)smoke_box1_bvh,
            15.0f
        );

    translate smoke_box1_translate =
        translate_create(
            (hittable_base*)&smoke_box1_rotate,
            (vec3) {
        -100.0f, 270.0f, 395.0f
    }
        );

    constant_medium smoke_medium1;
    memset(&smoke_medium1, 0, sizeof(smoke_medium1));

    constant_medium_from_color(
        &smoke_medium1,
        (hittable_base*)&smoke_box1_translate,
        0.01f,
        (vec3) {
        0.0f, 0.0f, 0.0f
    }
    );


    /*
     * ============================================================
     * SMOKE BOX #2
     * ============================================================
     */

    quad* smoke_box2_quads =
        box_sides(
            (vec3) {
        0.0f, 0.0f, 0.0f
    },
            (vec3) {
        165.0f, 165.0f, 165.0f
    },
            (material_base*)&white
        );

    if (!smoke_box2_quads)
    {
        fprintf(stderr, "Failed to allocate smoke box #2.\n");

        bvh_node_destroy(smoke_box1_bvh);
        free(smoke_box1_quads);

        bvh_node_destroy(ground_bvh);
        free(ground_quads);

        return NULL;
    }

    hittable_base* smoke_box2_ptrs[6];

    for (int i = 0; i < 6; ++i)
    {
        smoke_box2_ptrs[i] =
            (hittable_base*)&smoke_box2_quads[i];
    }

    bvh_node* smoke_box2_bvh =
        bvh_node_create(smoke_box2_ptrs, 0, 6);

    if (!smoke_box2_bvh)
    {
        fprintf(stderr, "Failed to create smoke box #2 BVH.\n");

        free(smoke_box2_quads);

        bvh_node_destroy(smoke_box1_bvh);
        free(smoke_box1_quads);

        bvh_node_destroy(ground_bvh);
        free(ground_quads);

        return NULL;
    }

    rotate_y smoke_box2_rotate =
        rotate_y_create(
            (hittable_base*)smoke_box2_bvh,
            -18.0f
        );

    translate smoke_box2_translate =
        translate_create(
            (hittable_base*)&smoke_box2_rotate,
            (vec3) {
        130.0f, 0.0f, 65.0f
    }
        );

    constant_medium smoke_medium2;
    memset(&smoke_medium2, 0, sizeof(smoke_medium2));

    constant_medium_from_color(
        &smoke_medium2,
        (hittable_base*)&smoke_box2_translate,
        0.01f,
        (vec3) {
        1.0f, 1.0f, 1.0f
    }
    );


    /*
     * ============================================================
     * SMALL SPHERES
     * ============================================================
     */

    sphere* small_spheres =
        malloc(sizeof(sphere) * FINAL_SMALL_SPHERE_COUNT);

    hittable_base** small_sphere_ptrs =
        malloc(sizeof(hittable_base*) * FINAL_SMALL_SPHERE_COUNT);

    if (!small_spheres || !small_sphere_ptrs)
    {
        fprintf(stderr, "Failed to allocate small spheres.\n");

        free(small_spheres);
        free(small_sphere_ptrs);

        bvh_node_destroy(smoke_box2_bvh);
        free(smoke_box2_quads);

        bvh_node_destroy(smoke_box1_bvh);
        free(smoke_box1_quads);

        bvh_node_destroy(ground_bvh);
        free(ground_quads);

        return NULL;
    }

    for (int i = 0; i < FINAL_SMALL_SPHERE_COUNT; ++i)
    {
        vec3 center =
            random_vec3_in_range(0.0f, 165.0f);

        small_spheres[i] =
            sphere_stationary(
                center,
                10.0f,
                (material_base*)&white
            );

        small_sphere_ptrs[i] =
            (hittable_base*)&small_spheres[i];
    }

    bvh_node* small_sphere_bvh =
        bvh_node_create(
            small_sphere_ptrs,
            0,
            FINAL_SMALL_SPHERE_COUNT
        );

    free(small_sphere_ptrs);

    if (!small_sphere_bvh)
    {
        fprintf(stderr, "Failed to create small sphere BVH.\n");

        free(small_spheres);

        bvh_node_destroy(smoke_box2_bvh);
        free(smoke_box2_quads);

        bvh_node_destroy(smoke_box1_bvh);
        free(smoke_box1_quads);

        bvh_node_destroy(ground_bvh);
        free(ground_quads);

        return NULL;
    }

    rotate_y small_spheres_rotate =
        rotate_y_create(
            (hittable_base*)small_sphere_bvh,
            15.0f
        );

    translate small_spheres_translate =
        translate_create(
            (hittable_base*)&small_spheres_rotate,
            (vec3) {
        -100.0f, 270.0f, 395.0f
    }
        );


    /*
     * ============================================================
     * WORLD
     * ============================================================
     *
     * THERE ARE 11 OBJECTS.
     *
     * 0  ground BVH
     * 1  area light
     * 2  moving orange sphere
     * 3  glass sphere
     * 4  metal sphere
     * 5  blue boundary sphere
     * 6  blue medium
     * 7  atmosphere
     * 8  Earth
     * 9  Perlin sphere
     * 10 transformed small-sphere BVH
     */

#define FINAL_WORLD_OBJECT_COUNT 11

    hittable_base* world_storage =
        malloc(sizeof(hittable_base) * FINAL_WORLD_OBJECT_COUNT);

    if (!world_storage)
    {
        fprintf(stderr, "Failed to allocate world storage.\n");

        bvh_node_destroy(small_sphere_bvh);
        free(small_spheres);

        bvh_node_destroy(smoke_box2_bvh);
        free(smoke_box2_quads);

        bvh_node_destroy(smoke_box1_bvh);
        free(smoke_box1_quads);

        bvh_node_destroy(ground_bvh);
        free(ground_quads);

        return NULL;
    }

    memset(
        world_storage,
        0,
        sizeof(hittable_base) * FINAL_WORLD_OBJECT_COUNT
    );

    hittable_list world =
        hittable_list_init(FINAL_WORLD_OBJECT_COUNT);

    /*
     * The list initializer deliberately does not allocate.
     * We provide the storage ourselves.
     */
    world.objects = world_storage;


    /*
     * 0. Ground BVH
     */
    hittable_list_add(
        &world,
        (hittable_base*)ground_bvh
    );

    /*
     * IMPORTANT:
     *
     * Do NOT destroy ground_bvh here.
     *
     * world_storage now contains a COPY of the BVH wrapper,
     * but its left/right pointers still refer to the original
     * BVH children.
     *
     * We only free the wrapper allocation.
     */
    free(ground_bvh);
    ground_bvh = NULL;


    /*
     * 1. Area light
     */
    quad area_light =
        quad_create(
            (vec3) {
        123.0f, 554.0f, 147.0f
    },
            (vec3) {
        300.0f, 0.0f, 0.0f
    },
            (vec3) {
        0.0f, 0.0f, 265.0f
    },
            (material_base*)&light
        );

    hittable_list_add(
        &world,
        (hittable_base*)&area_light
    );


    /*
     * 2. Moving orange sphere
     */
    sphere moving_orange =
        sphere_moving(
            (vec3) {
        400.0f, 400.0f, 200.0f
    },
            (vec3) {
        430.0f, 400.0f, 200.0f
    },
            50.0f,
            (material_base*)&orange
        );

    hittable_list_add(
        &world,
        (hittable_base*)&moving_orange
    );


    /*
     * 3. Glass sphere
     */
    sphere glass_sphere =
        sphere_stationary(
            (vec3) {
        260.0f, 150.0f, 45.0f
    },
            50.0f,
            (material_base*)&glass
        );

    hittable_list_add(
        &world,
        (hittable_base*)&glass_sphere
    );


    /*
     * 4. Metal sphere
     */
    sphere metal_sphere =
        sphere_stationary(
            (vec3) {
        0.0f, 150.0f, 145.0f
    },
            50.0f,
            (material_base*)&metal_mat
        );

    hittable_list_add(
        &world,
        (hittable_base*)&metal_sphere
    );


    /*
     * 5. Blue boundary sphere
     */
    sphere blue_boundary =
        sphere_stationary(
            (vec3) {
        360.0f, 150.0f, 145.0f
    },
            70.0f,
            (material_base*)&glass
        );

    hittable_list_add(
        &world,
        (hittable_base*)&blue_boundary
    );

    /*
     * 6. Blue medium
     */
    constant_medium blue_medium;
    memset(&blue_medium, 0, sizeof(blue_medium));

    constant_medium_from_color(
        &blue_medium,
        (hittable_base*)&blue_boundary,
        0.2f,
        (vec3) {
        0.2f, 0.4f, 0.9f
    }
    );

    hittable_list_add(
        &world,
        (hittable_base*)&blue_medium
    );


    /*
     * 7. Atmosphere
     */
    sphere atmosphere_boundary =
        sphere_stationary(
            (vec3) {
        0.0f, 0.0f, 0.0f
    },
            5000.0f,
            (material_base*)&glass
        );

    constant_medium atmosphere;
    memset(&atmosphere, 0, sizeof(atmosphere));

    constant_medium_from_color(
        &atmosphere,
        (hittable_base*)&atmosphere_boundary,
        0.0001f,
        (vec3) {
        1.0f, 1.0f, 1.0f
    }
    );

    hittable_list_add(
        &world,
        (hittable_base*)&atmosphere
    );


    /*
     * 8. Earth
     */
    sphere earth_placeholder_sphere =
        sphere_stationary(
            (vec3) {
        400.0f, 200.0f, 400.0f
    },
            100.0f,
            (material_base*)&earth_placeholder
        );

    hittable_list_add(
        &world,
        (hittable_base*)&earth_placeholder_sphere
    );


    /*
     * 9. Perlin sphere
     */
    sphere perlin_sphere =
        sphere_stationary(
            (vec3) {
        220.0f, 280.0f, 300.0f
    },
            80.0f,
            (material_base*)&perlin_material
        );

    hittable_list_add(
        &world,
        (hittable_base*)&perlin_sphere
    );


    /*
     * 10. Transformed 1000-sphere BVH
     */
    hittable_list_add(
        &world,
        (hittable_base*)&small_spheres_translate
    );


    /*
     * This MUST be 11.
     */
    if (world.num_objects != FINAL_WORLD_OBJECT_COUNT)
    {
        fprintf(
            stderr,
            "WARNING: final scene expected %d world objects, got %llu.\n",
            FINAL_WORLD_OBJECT_COUNT,
            (unsigned long long)world.num_objects
        );

        /*
         * Do not continue after this.
         *
         * If this happens, the list has been corrupted or an
         * object was added/removed unexpectedly.
         */
        bvh_node_destroy(small_sphere_bvh);
        free(small_spheres);

        bvh_node_destroy(smoke_box2_bvh);
        free(smoke_box2_quads);

        bvh_node_destroy(smoke_box1_bvh);
        free(smoke_box1_quads);

        free(world_storage);
        free(ground_quads);

        return NULL;
    }


    /*
     * ============================================================
     * ROOT BVH
     * ============================================================
     */

    hittable_base* world_ptrs[FINAL_WORLD_OBJECT_COUNT];

    for (u64 i = 0; i < world.num_objects; ++i)
    {
        world_ptrs[i] =
            &world.objects[i];
    }

    bvh_node* root =
        bvh_node_create(
            world_ptrs,
            0,
            world.num_objects
        );

    if (!root)
    {
        fprintf(stderr, "Failed to create final-scene root BVH.\n");

        bvh_node_destroy(small_sphere_bvh);
        free(small_spheres);

        bvh_node_destroy(smoke_box2_bvh);
        free(smoke_box2_quads);

        bvh_node_destroy(smoke_box1_bvh);
        free(smoke_box1_quads);

        free(world_storage);
        free(ground_quads);

        return NULL;
    }


    /*
     * The render list now contains exactly one object:
     * the root BVH.
     *
     * Do NOT change world.objects to root.
     *
     * Keep world.objects pointing at world_storage because
     * root contains pointers into world_storage.
     */
    world.num_objects = 1;


    /*
     * ============================================================
     * CAMERA
     * ============================================================
     */

    camera cam;
    memset(&cam, 0, sizeof(camera));

    cam.image_width = image_width;
    cam.image_height = image_width;

    cam.aspect_ratio = 1.0f;

    cam.samples_per_pixel = samples_per_pixel;
    cam.max_depth = max_depth;

    cam.background = (vec3){ 0.0f, 0.0f, 0.0f };

    cam.vfov = 40.0f;

    cam.lookfrom = (vec3){ 478.0f, 278.0f, -600.0f };
    cam.lookat = (vec3){ 278.0f, 278.0f, 0.0f };
    cam.vup = (vec3){ 0.0f, 1.0f, 0.0f };

    cam.defocus_angle = 0.0f;
    cam.focus_dist = 10.0f;

    camera_init(&cam);


    /*
     * ============================================================
     * IMAGE
     * ============================================================
     */

    size_t image_size =
        (size_t)image_width *
        (size_t)image_width *
        4;

    u8* image_buffer = malloc(image_size);

    if (!image_buffer)
    {
        fprintf(stderr, "Failed to allocate image buffer.\n");

        bvh_node_destroy(root);

        bvh_node_destroy(small_sphere_bvh);
        free(small_spheres);

        bvh_node_destroy(smoke_box2_bvh);
        free(smoke_box2_quads);

        bvh_node_destroy(smoke_box1_bvh);
        free(smoke_box1_quads);

        free(world_storage);
        free(ground_quads);

        return NULL;
    }

    memset(image_buffer, 0, image_size);

    start_timer();

    /*
     * IMPORTANT:
     *
     * world.objects still points at world_storage.
     * world.num_objects is 1.
     *
     * Therefore camera sees the root BVH only.
     */
    world.objects = (hittable_base*)root;

    camera_render_image_multithreaded(
        &cam,
        image_buffer,
        &world
    );

    double time_in_seconds = end_timer();

    printf(
        "Final scene rendered in %0.01f seconds.\n",
        time_in_seconds
    );


    /*
     * ============================================================
     * CLEANUP
     * ============================================================
     */

     /*
      * Root destroys its BVH nodes.
      */
    bvh_node_destroy(root);

    /*
     * Root cannot see through translate -> rotate_y -> BVH,
     * so this is independently destroyed.
     */
    bvh_node_destroy(small_sphere_bvh);

    /*
     * Same for the smoke boxes.
     */
    bvh_node_destroy(smoke_box1_bvh);
    bvh_node_destroy(smoke_box2_bvh);

    /*
     * Leaf storage.
     */
    free(small_spheres);

    free(smoke_box1_quads);
    free(smoke_box2_quads);

    free(ground_quads);

    /*
     * Root BVH has now been destroyed, so it is safe to free
     * the storage it referenced.
     */
    //free(world_storage);

    /*
     * hittable_list_destroy() does not free storage.
     * Its API is preserved.
     */
    //hittable_list_destroy(&world);

    return image_buffer;
}

int main() {
    create_window(WIDTH, HEIGHT);

    glViewport(0, 0, WIDTH, HEIGHT);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    const char* vertex_src = "#version 330 core\nlayout (location = 0) in vec2 aPos;\nlayout (location = 1) in vec2 aTex;\nout vec2 tex_coord;\nvoid main() { tex_coord = aTex; gl_Position = vec4(aPos, 0.0, 1.0); }";
    const char* fragment_src = "#version 330 core\nin vec2 tex_coord;\nout vec4 frag_color;\nuniform sampler2D screen_texture;\nvoid main() { frag_color = texture(screen_texture, tex_coord); }";

    GLuint shader_program = create_shader_program(vertex_src, fragment_src);

    float quad_vertices[] = {
        // positions   // tex coords
        -1.0f,  1.0f,  0.0f, 1.0f,
        -1.0f, -1.0f, 0.0f, 0.0f,
         1.0f, -1.0f, 1.0f, 0.0f,

        -1.0f,  1.0f,  0.0f, 1.0f,
         1.0f, -1.0f,  1.0f, 0.0f,
         1.0f,  1.0f,  1.0f, 1.0f
    };

    GLuint vao, vbo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad_vertices), quad_vertices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    glBindVertexArray(0);

    uint8_t* image_buffer = final_scene(WIDTH, 100, 50);

    //memset(image_buffer, 0, WIDTH * HEIGHT * 4);

    GLuint tex_id;
    glGenTextures(1, &tex_id);
    glBindTexture(GL_TEXTURE_2D, tex_id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, WIDTH, HEIGHT, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_buffer);

    // Main loop
    while (!should_quit())
    {
        message_loop();

        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader_program);
        glBindVertexArray(vao);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, tex_id);

        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, WIDTH, HEIGHT, GL_RGBA, GL_UNSIGNED_BYTE, image_buffer);

        glUniform1i(glGetUniformLocation(shader_program, "screen_texture"), 0);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        swap_buffers();
    }

    free(image_buffer);
    destroy_window();

    _CrtDumpMemoryLeaks();
    return 0;
}