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
#include "hittable_list.h"
#include "camera.h"
#include "bvh_node.h"
#include "helper_functions.h"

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

    camera cam;
    memset(&cam, 0, sizeof(camera));
    cam.image_width = WIDTH;
    cam.image_height = HEIGHT;
    cam.aspect_ratio = (real)WIDTH / (real)HEIGHT;
    cam.lookfrom = (vec3){ 13.0f, 2.0f, 3.0f };
    cam.lookat = (vec3){ 0.0f, 0.0f, 0.0f };
    cam.vup = (vec3){ 0.0f, 1.0f, 0.0f };
    //cam.samples_per_pixel = 10000;
    //cam.max_depth = 50;
    cam.samples_per_pixel = 10000;
    cam.max_depth = 500;
    cam.vfov = 20;
    cam.defocus_angle = 0.6f; // 0.0f - razor sharp
    cam.focus_dist = 10.0f;
    camera_init(&cam);

    /*
    lambertian l[2] =
    {
        { lambertian_scatter, material_type_lambertian, (vec3) { 0.8f, 0.8f, 0.0f } },
        { lambertian_scatter, material_type_lambertian, (vec3) { 0.1f, 0.2f, 0.5f } }
    };

    metal m[1] =
    {
        { metal_scatter, material_type_metal, (vec3) { 0.8f, 0.6f, 0.2f }, 1.0f }
    };

    dielectric d[2] =
    {
        { dielectric_scatter, material_type_dielectric, 1.5f },
        { dielectric_scatter, material_type_dielectric, 1.0f / 1.5f }
    };

    sphere spheres[5] =
    {
        { sphere_hit, hittable_type_sphere, (vec3) { 0.0f, -100.5f, -1.0f }, 100.0f,    (material_base*)&l[0] },
        { sphere_hit, hittable_type_sphere, (vec3) { 0.0f, 0.0f, -1.2f }, 0.5f,         (material_base*)&l[1] },
        { sphere_hit, hittable_type_sphere, (vec3) { -1.0f, 0.0f, -1.0f }, 0.5f,        (material_base*)&d[0] },
        { sphere_hit, hittable_type_sphere, (vec3) { -1.0f, 0.0f, -1.0f }, 0.4f,        (material_base*)&d[1] },
        { sphere_hit, hittable_type_sphere, (vec3) { 1.0f, 0.0f, -1.0f }, 0.5f,         (material_base*)&m[0] },
    };
    */

    material_base mtls[484];
    memset(&mtls, 0, sizeof(material_base) * 484);
    sphere objects[488];
    memset(&objects, 0, sizeof(sphere) * 488);

    hittable_list world = hittable_list_init(488);
    world.objects = (hittable_base*)&objects[0];

    solid_color sc[2] = { 0 };
    checker_texture checker_tex = { 0 };
    textured_lambertian ground_material = textured_lambertian_create_checker(0.32f, (vec3) { 0.2f, 0.3f, 0.1f }, (vec3) { 0.9f, 0.9f, 0.9f }, & sc[0], & sc[1], & checker_tex);

    objects[0] = sphere_stationary((vec3) { 0.0f, -1000.0f, 0.0f }, 1000.0f, (material_base*)&ground_material);

    for (i32 a = -11; a < 11; ++a)
    {
        for (i32 b = -11; b < 11; ++b)
        {
            real choose_mat = random_real();
            vec3 center = { a + 0.9f * random_real(), 0.2f, b + 0.9f * random_real() };

            i32 index = (a + 11) * 22 + (b + 11);
            material_base* mtl_base = &mtls[index];

            if (choose_mat < 0.8f)
            {
                // diffuse
                vec3 albedo = vec3_multiply(random_vec3(), random_vec3());
                *(lambertian*)mtl_base = (lambertian){ lambertian_scatter, material_type_lambertian, albedo };
                // vec3 center_2 = vec3_add(center, (vec3) { 0.0f, random_real_in_range(0, 0.5f), 0.0f });
                objects[index + 1] = sphere_stationary(center, 0.2f, mtl_base); // sphere_moving(center, center_2, 0.2f, mtl_base);
            }
            else if (choose_mat < 0.95f)
            {
                // metal
                vec3 albedo = random_vec3_in_range(0.5f, 1.0f);
                real fuzz = random_real_in_range(0.0f, 0.5f);
                *(metal*)mtl_base = (metal){ metal_scatter, material_type_metal, albedo };
                objects[index + 1] = sphere_stationary(center, 0.2f, mtl_base);
            }
            else
            {
                *(dielectric*)mtl_base = (dielectric){ dielectric_scatter, material_type_dielectric, 1.5f };
                objects[index + 1] = sphere_stationary(center, 0.2f, mtl_base);
            }
        }
    }

    dielectric d = (dielectric){ dielectric_scatter, material_type_dielectric, 1.5f };
    objects[485] = sphere_stationary((vec3) { 0.0f, 1.0f, 0.0f }, 1.0f, (material_base*)&d);

    lambertian l = (lambertian){ lambertian_scatter, material_type_lambertian, (vec3) { 0.4f, 0.2f, 0.1f } };
    objects[486] = sphere_stationary((vec3) { -4.0f, 1.0f, 0.0f }, 1.0f, (material_base*)&l);

    metal m = (metal){ metal_scatter, material_type_metal, (vec3) { 0.7f, 0.6f, 0.5f } };
    objects[487] = sphere_stationary((vec3) { 4.0f, 1.0f, 0.0f }, 1.0f, (material_base*)&m);

    for (u64 i = 0; i < world.num_allocated_objects; ++i)
    {
        hittable_list_add(&world, &world.objects[i]);
    }

    hittable_base* objects_ptrs[488] = { 0 };
    for (u64 i = 0; i < 488; ++i)
       objects_ptrs[i] = &world.objects[i];

    bvh_node* root = bvh_node_create(objects_ptrs, 0, 488);

    world.objects = (hittable_base*)&root[0];
    world.num_objects = 1; // one root node

    start_timer();

    // camera_render_image(&cam, image_buffer, &world);

    camera_render_image_multithreaded(&cam, image_buffer, &world);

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