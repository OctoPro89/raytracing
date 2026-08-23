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

    uint8_t* image_buffer = malloc(WIDTH * HEIGHT * 4);

    memset(image_buffer, 0, WIDTH * HEIGHT * 4);

    GLuint tex_id;
    glGenTextures(1, &tex_id);
    glBindTexture(GL_TEXTURE_2D, tex_id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, WIDTH, HEIGHT, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_buffer);

    //
    // --  RAYTRACE --
    //

#define NUM_OBJECTS 8

    camera cam;
    memset(&cam, 0, sizeof(camera));
    cam.image_width = WIDTH;
    cam.image_height = HEIGHT;
    cam.aspect_ratio = 1.0f;
    cam.lookfrom = (vec3){ 278.0f, 278.0f, -800.0f };
    cam.lookat = (vec3){ 278.0f, 278.0f, 0.0f };
    cam.vup = (vec3){ 0.0f, 1.0f, 0.0f };
    //cam.samples_per_pixel = 10000;
    //cam.max_depth = 50;
    cam.samples_per_pixel = 100;
    cam.max_depth = 50;
    cam.vfov = 40.0f;
    cam.background = (vec3){ 0.0f, 0.0f, 0.0f };
    cam.defocus_angle = 0.0f; // 0.0f - razor sharp
    cam.focus_dist = 10.0f;
    camera_init(&cam);

    hittable_base objects[NUM_OBJECTS];
    memset(&objects, 0, sizeof(hittable_base) * NUM_OBJECTS);
    hittable_list world = hittable_list_init(NUM_OBJECTS);
    world.objects = objects;

    solid_color sc;
    sc.albedo = (vec3){ 7.0f, 7.0f, 7.0f };
    sc.value = solid_color_value;
    diffuse_light difflight;
    difflight.emitted = diffuse_light_emitted;
    difflight.type = material_type_diffuse_light;
    difflight.tex = (texture*)&sc;

    lambertian l[3] =
    {
        { lambertian_scatter, NULL, material_type_lambertian, (vec3) { .65f, .05f, .05f } },
        { lambertian_scatter, NULL, material_type_lambertian, (vec3) { .73f, .73f, .73f } },
        { lambertian_scatter, NULL, material_type_lambertian, (vec3) { .12f, .45f, .15f } },
    };

    quad box[6] =
    {
        quad_create(
            (vec3) {
                555.0f, 0.0f, 0.0f
            },
            (vec3) {
                0.0f, 555.0f, 0.0f
            },
            (vec3) {
                0.0f, 0.0f, 555.0f
            },
            (material_base*)&l[2]
        ),

        quad_create(
            (vec3) {
                0.0f, 0.0f, 0.0f
            },
            (vec3) {
                0.0f, 555.0f, 0.0f
            },
            (vec3) {
                0.0f, 0.0f, 555.0f
            },
            (material_base*)&l[0]
        ),

        quad_create(
            (vec3) {
                113.0f, 554.0f, 127.0f
            },
            (vec3) {
                330.0f, 0.0f, 0.0f
            },
            (vec3) {
                0.0f, 0.0f, 305.0f
            },
            (material_base*)&difflight
        ),

        quad_create(
            (vec3) {
                0.0f, 0.0f, 0.0f
            },
            (vec3) {
                555.0f, 0.0f, 0.0f
            },
            (vec3) {
                0.0f, 0.0f, 555.0f
            },
            (material_base*)&l[1]
        ),

            // CEILING
            quad_create(
                (vec3) {
                    555.0f, 555.0f, 555.0f
                },
                (vec3) {
                    -555.0f, 0.0f, 0.0f
                },
                (vec3) {
                    0.0f, 0.0f, -555.0f
                },
                (material_base*)&l[1]
            ),

            // BACK WALL
            quad_create(
                (vec3) {
                    0.0f, 0.0f, 555.0f
                },
                (vec3) {
                    555.0f, 0.0f, 0.0f
                },
                (vec3) {
                    0.0f, 555.0f, 0.0f
                },
                (material_base*)&l[1]
            ),
    };

    for (int i = 0; i < 6; ++i)
    {
        hittable_list_add(&world, (hittable_base*)&box[i]);
    }

    quad* q = box_sides(
        (vec3) {
        0, 0, 0
    },
        (vec3) {
        165, 330, 165
    },
        (material_base*)&l[1]
    );

    hittable_base* box_objects[6];

    for (int i = 0; i < 6; ++i)
        box_objects[i] = (hittable_base*)&q[i];

    bvh_node* box_bvh = bvh_node_create(box_objects, 0, 6);

    rotate_y ry = rotate_y_create(
        (hittable_base*)box_bvh,
        15.0f
    );

    translate trans = translate_create(
        (hittable_base*)&ry,
        (vec3) {
        265.0f, 0.0f, 295.0f
    }
    );

    constant_medium med;
    constant_medium_from_color(
        &med,
        (hittable_base*)&trans,
        0.01f,
        (vec3) {
        0.0f, 0.0f, 0.0f
    }
    );

    hittable_list_add(&world, (hittable_base*)&med);

    quad* q2 = box_sides(
        (vec3) {
        0, 0, 0
    },
        (vec3) {
        165, 165, 165
    },
        (material_base*)&l[1]
    );

    hittable_base* box_objects2[6];

    for (int i = 0; i < 6; ++i)
        box_objects2[i] = (hittable_base*)&q2[i];

    bvh_node* box_bvh2 = bvh_node_create(box_objects2, 0, 6);

    rotate_y ry2 = rotate_y_create(
        (hittable_base*)box_bvh2,
        -18.0f
    );

    translate trans2 = translate_create(
        (hittable_base*)&ry2,
        (vec3) {
        130.0f, 0.0f, 65.0f
    }
    );

    constant_medium med2;
    constant_medium_from_color(
        &med2,
        (hittable_base*)&trans2,
        0.01f,
        (vec3) {
        1.0f, 1.0f, 1.0f
    }
    );

    hittable_list_add(&world, (hittable_base*)&med2);

    hittable_base* objects_ptrs[NUM_OBJECTS] = { 0 };
    for (u64 i = 0; i < NUM_OBJECTS; ++i)
        objects_ptrs[i] = &world.objects[i];

    bvh_node* root = bvh_node_create(objects_ptrs, 0, NUM_OBJECTS);

    world.objects = (hittable_base*)&root[0];
    world.num_objects = 1; // one root node

    start_timer();

    //camera_render_image(&cam, image_buffer, &world);
    camera_render_image_multithreaded(&cam, image_buffer, &world);

    free(q);
    free(q2);
    bvh_node_destroy(box_bvh2);
    bvh_node_destroy(box_bvh);
    bvh_node_destroy(root);
    hittable_list_destroy(&world);

    double time_in_seconds = end_timer();
    printf("Rendered in %0.01f seconds.\n", time_in_seconds);

    //
    // --  RAYTRACE --
    //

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