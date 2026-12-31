#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include "display.h"
#include "vector.h"
#include "mesh.h"
#include "array.h"
#include "matrix.h"
#include "light.h"

triangle_t* triangles_to_render = NULL; 

bool is_running = false;
float fov_factor = 600;
vec3_t camera_position = { 0, 0, 0};
mat4_t proj_matrix;
int previous_frame_time = 0;
light_t light = {
    .direction = {0, 0, 1}
};

point_light_t point_light = {
    .position = {3 , 0, 5}
};



// se inicializa la ventana de sdl y se chequean si hay errores

// el color buffer define un espacio de memoria en el que se van a guardar los datos de los colores de los pixeles
//buffer_texture crea la textura que despues era utilizada para dibujar en la pantalla
// Center the model for rotation and fit its longest side to two units.
static void fit_mesh_to_view(void){
    int count = array_length(mesh.vertices);
    if (!count) return;
    vec3_t min = mesh.vertices[0], max = min;
    for (int i = 1; i < count; i++){
        vec3_t v = mesh.vertices[i];
        min.x = fminf(min.x, v.x);
        min.y = fminf(min.y, v.y);
        min.z = fminf(min.z, v.z);
        max.x = fmaxf(max.x, v.x);
        max.y = fmaxf(max.y, v.y);
        max.z = fmaxf(max.z, v.z);
    }
    vec3_t size = vec3_sub(max, min);
    float extent = fmaxf(size.x, fmaxf(size.y, size.z));
    if (extent == 0) return;
    vec3_t center = vec3_mul(vec3_add(min, max), 0.5f);
    for (int i = 0; i < count; i++){
        mesh.vertices[i] = vec3_mul(vec3_sub(mesh.vertices[i], center), 2.0f / extent);
    }
}

void setup(void){
    render_method = RENDER_WIRE;
    cull_method = CULL_BACKFACE;

    color_buffer = (uint32_t*) malloc(sizeof(uint32_t)* window_width*window_height);

    color_buffer_texture = SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING, window_width, window_height);
    

    const float pi = 3.14159265358979323846f;
    float fov = pi / 3.0f; //180/3
    float aspect = (float)window_height / (float)window_width; 
    float znear = 0.1;
    float zfar = 100.0;
    
    proj_matrix = mat4_make_perspective(fov, aspect, znear, zfar);
    //load_obj_file_data("src/assets/cube.obj");
    load_cube_mesh_data();
    fit_mesh_to_view();
    
}



//evalua si se apreta la letra escape, si si, se cierra
void process_input(void){
    SDL_Event event;
    SDL_PollEvent(&event);

    switch(event.type){
        case SDL_QUIT:
            is_running = false;
            break;
        case SDL_KEYDOWN:
            if (event.key.keysym.sym == SDLK_ESCAPE)
                is_running = false;
            if (event.key.keysym.sym == SDLK_1)
                render_method = RENDER_WIRE_VERTEX;
            if (event.key.keysym.sym == SDLK_2)
                render_method = RENDER_WIRE;
            if (event.key.keysym.sym == SDLK_3)
                render_method = RENDER_FILL_TRIANGLE;
            if (event.key.keysym.sym == SDLK_4)
                render_method = RENDER_FILL_TRIANGLE_WIRE;
            if (event.key.keysym.sym == SDLK_c)
                cull_method = CULL_BACKFACE;
            if (event.key.keysym.sym == SDLK_d)
                cull_method = CULL_NONE;
            if (event.key.keysym.sym == SDLK_5)
                light_method = LIGHT_DIRECTIONAL;
            if (event.key.keysym.sym == SDLK_6)
                light_method = LIGHT_POINT;
            if (event.key.keysym.sym == SDLK_7)
                light_method = LIGHT_NONE;
            break;
    }

}

// la funcion render coor buffer toma loz pixeles en el buffer de colores y los subre a una textura sdl en la que luego se van 
// a mostrar en pantalla



void update(void){
    //define el tiempo del delay, time_to_wait es 
    int time_to_wait = FRAME_TARGET_TIME - (SDL_GetTicks() - previous_frame_time);


    
    if (time_to_wait > 0 && time_to_wait <= FRAME_TARGET_TIME){
        SDL_Delay(time_to_wait);
    }

    //initialize the array of triangles to render
    triangles_to_render = NULL;


    previous_frame_time = SDL_GetTicks();

    mesh.rotation.x += .009;
    mesh.rotation.y += .009;
    mesh.rotation.z += .009;

    mesh.scale.x += 0.00;
    mesh.scale.y += 0.00;
    mesh.translation.x += 0.0;
    mesh.translation.y += 0.0;
    mesh.translation.z = 5.0;

    mat4_t scale_matrix = mat4_make_scale(mesh.scale.x, mesh.scale.y, mesh.scale.z);
    mat4_t translation_matrix = mat4_make_translation(mesh.translation.x, mesh.translation.y, mesh.translation.z);
    mat4_t rotation_matrix_x = mat4_make_rotation_x(mesh.rotation.x);
    mat4_t rotation_matrix_y = mat4_make_rotation_y(mesh.rotation.y);
    mat4_t rotation_matrix_z = mat4_make_rotation_z(mesh.rotation.z);

    int num_faces = array_length(mesh.faces);

    if(light_method == LIGHT_POINT){
        //incrementar el angulo de rotacion de luz
    }

    for (int i = 0; i < num_faces; i++){
        face_t mesh_face = mesh.faces[i];
        vec3_t face_vertices[3];
        face_vertices[0] = mesh.vertices[mesh_face.a-1];
        face_vertices[1] = mesh.vertices[mesh_face.b-1];
        face_vertices[2] = mesh.vertices[mesh_face.c-1];
        vec4_t transformed_vertices[3];


        for (int j = 0; j < 3; j++){
            vec4_t transformed_vertex = vec4_from_vec3(face_vertices[j]);

            mat4_t world_matrix = mat4_identity();

            world_matrix = mat4_mul_mat4(scale_matrix, world_matrix);
            world_matrix = mat4_mul_mat4(rotation_matrix_z, world_matrix);
            world_matrix = mat4_mul_mat4(rotation_matrix_x, world_matrix);
            world_matrix = mat4_mul_mat4(rotation_matrix_y, world_matrix);
            world_matrix = mat4_mul_mat4(translation_matrix, world_matrix);            


            //multiply all matrices and load the world matrix

            transformed_vertex = mat4_mul_vec4(world_matrix, transformed_vertex);

            
            /*transformed_vertex = mat4_mul_vec4(scale_matrix, transformed_vertex);
            transformed_vertex = mat4_mul_vec4(rotation_matrix_x, transformed_vertex);
            transformed_vertex = mat4_mul_vec4(rotation_matrix_y, transformed_vertex);
            transformed_vertex = mat4_mul_vec4(rotation_matrix_z, transformed_vertex);
            transformed_vertex = mat4_mul_vec4(translation_matrix, transformed_vertex);*/

            /*transformed_vertex = vec3_rotate_x(transformed_vertex, mesh.rotation.x);
            transformed_vertex = vec3_rotate_y(transformed_vertex, mesh.rotation.y);
            transformed_vertex = vec3_rotate_z(transformed_vertex, mesh.rotation.z);
            */
            //transformed_vertex.z += 5;
            //save the transformede vertex into the array of transforemd vertices
            transformed_vertices[j] = transformed_vertex;

        }

        vec3_t vector_a = vec3_from_vec4(transformed_vertices[0]);
        vec3_t vector_b = vec3_from_vec4(transformed_vertices[1]);
        vec3_t vector_c = vec3_from_vec4(transformed_vertices[2]);
        vec3_t vector_ab = vec3_sub(vector_b, vector_a);
        vec3_t vector_ac = vec3_sub(vector_c , vector_a);
        vec3_t normal = vec3_cross(vector_ab, vector_ac);
        vec3_normalize(&normal);
        static float point_light_angle = 0.0f;
        point_light_t point_light;
        uint32_t shaded_color = mesh_face.color;

        switch (light_method) {
            case LIGHT_DIRECTIONAL:

                float light_intensity = -vec3_dot(normal, light.direction);
                shaded_color = light_apply_intensity(
                    mesh_face.color,
                    light_intensity
                );
                break;

            case LIGHT_POINT:{

                const float radius = 3.0f;
                point_light_angle += 0.002f;

                point_light.position.x = mesh.translation.x + radius * cosf(point_light_angle);
                point_light.position.y = mesh.translation.y;
                point_light.position.z = mesh.translation.z + radius * sinf(point_light_angle);

                vec3_t centroid = {
                    .x = (vector_a.x + vector_b.x + vector_c.x) / 3.0f,
                    .y = (vector_a.y + vector_b.y + vector_c.y) / 3.0f,
                    .z = (vector_a.z + vector_b.z + vector_c.z) / 3.0f
                };
                vec3_t to_light = vec3_sub(point_light.position, centroid);
                vec3_normalize(&to_light);
                float light_intensity = vec3_dot(normal, to_light);
                shaded_color = light_apply_intensity(
                    mesh_face.color,
                    light_intensity
                );   

            }
                

            case LIGHT_NONE:
                break;
        }

    if (cull_method == CULL_BACKFACE) {

        vec3_normalize(&vector_ab);
        vec3_normalize(&vector_ac);
            //compute the face normal usign the cross product
            //vec3_t normal = vec3_cross(vector_ab, vector_ac);

            //fiind the vectoe between a point in the triangle and the camera
        vec3_t camera_ray = vec3_sub(camera_position, vector_a);
            

        //calculate how aling is the normal with the camera with the dot product

        float dot_normal_camera = vec3_dot(normal, camera_ray); 

        if (dot_normal_camera < 0){
            continue;
        }
    }


    vec4_t projected_points[3];
        
        //loop all three vertices to perform projection
    for (int j = 0; j < 3; j++){
        //vec2_t projected_point = project(transformed_vertices[j]);
        projected_points[j] = mat4_mul_vec4_project(proj_matrix, transformed_vertices[j]);


        
        //sclae into the view
        projected_points[j].x *= (window_width/2.0);
        projected_points[j].y *= (window_height/2.0);
            //scale ad translate projected points to the middle of the screen
        projected_points[j].x += (window_width/2.0);
        projected_points[j].y += (window_height/2.0);

            

    }

    //calculate the average  depth of each face based on the z values of the vertceies
    float avg_depth = (transformed_vertices[0].z + transformed_vertices[1].z  + transformed_vertices[2].z) / 3;


    triangle_t projected_triangle = {
        .points = {
            {projected_points[0].x, projected_points[0].y},
            {projected_points[1].x, projected_points[1].y},
            {projected_points[2].x, projected_points[2].y},
        },
        .color = shaded_color,
        .avg_depth = avg_depth
    };



        //save the projected triangles in the array of triangles to render
        //triangles_to_render[i] = projected_triangle;
        array_push(triangles_to_render, projected_triangle);

    }

//loop que se ocupa de ubicar calas caras en orden de adelante para atras
    for(int i = 0; i < array_length(triangles_to_render) - 1; i++){
        for (int j = 0; j < array_length(triangles_to_render) - 1 - i; j++){
            if (triangles_to_render[j].avg_depth < triangles_to_render[j+1].avg_depth){
                sort_swap(&triangles_to_render[j], &triangles_to_render[j+1]);
        }        
    }
} 

  /*  for (int i = 0; i < N_POINTS; i++){
        
        vec3_t point = cube_points[i];

        vec3_t transformed_point = vec3_rotate_x(point, cube_rotation.x);
        transformed_point = vec3_rotate_y(transformed_point, cube_rotation.y);
        transformed_point = vec3_rotate_z(transformed_point, cube_rotation.z);
        //move the points away from the camera
        transformed_point.z -= camera_position.z;
        //project the current point
        vec2_t projected_point = project(transformed_point);
        //save the projected 2D vector in the array projected points
        projected_points[i] = projected_point;
    }*/
}


void render(void){
    draw_grid(0xFF121212);

    int num_triangles = array_length(triangles_to_render);

    for (int i = 0; i < num_triangles; i++){
        triangle_t triangle = triangles_to_render[i];

        if (render_method == RENDER_FILL_TRIANGLE || render_method == RENDER_FILL_TRIANGLE_WIRE) {
            draw_filled_triangle(
                triangle.points[0].x, triangle.points[0].y,
                triangle.points[1].x, triangle.points[1].y,
                triangle.points[2].x, triangle.points[2].y,
                triangle.color
            );
        };

        if (render_method == RENDER_WIRE || render_method == RENDER_WIRE_VERTEX || render_method == RENDER_FILL_TRIANGLE_WIRE){
            draw_triangle(
                triangle.points[0].x, triangle.points[0].y,
                triangle.points[1].x, triangle.points[1].y,
                triangle.points[2].x, triangle.points[2].y,
                0xFFFFFFFF
            );
        };

        if (render_method == RENDER_WIRE_VERTEX) {
            draw_rectangle(triangle.points[0].x - 3, triangle.points[0].y - 3, 6, 6, 0xFFFFFFFF);
            draw_rectangle(triangle.points[1].x - 3, triangle.points[1].y - 3, 6, 6, 0xFFFFFFFF);
            draw_rectangle(triangle.points[2].x - 3, triangle.points[2].y - 3, 6, 6, 0xFFFFFFFF);
        }
    }
    //SDL_SetRenderDrawColor(renderer, 100,100,100,100);
    //SDL_RenderClear(renderer);
    //draw_rectangle(500,200,200,350,0xFFFFFF);

    //clear the array of triangles to render after every loop
    //draw_filled_triangle(100, 200, 500, 350, 200, 600, 0xFFFFFFFF);
    array_free(triangles_to_render);
    render_color_buffer();
    clear_color_buffer(0x000000);
    SDL_RenderPresent(renderer);
}

void free_resources(void){
    free(color_buffer);
    array_free(mesh.faces);
    array_free(mesh.vertices);

}

int main(){
    is_running = initialize_window();

    setup();

    while (is_running) {
        process_input();
        update();
        render();
    }

    destroy_window();
    free_resources();
    return 0;
}
