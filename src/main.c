#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include "display.h"
#include "vector.h"
#include "mesh.h"
#include "array.h"

triangle_t* triangles_to_render = NULL; 

bool is_running = false;
float fov_factor = 600;
vec3_t camera_position = { 0, 0, 0};
int previous_frame_time = 0;
// se inicializa la ventana de sdl y se chequean si hay errores

// el color buffer define un espacio de memoria en el que se van a guardar los datos de los colores de los pixeles
//buffer_texture crea la textura que despues era utilizada para dibujar en la pantalla
void setup(void){
    color_buffer = (uint32_t*) malloc(sizeof(uint32_t)* window_width*window_height);

    color_buffer_texture = SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING, window_width, window_height);
    load_obj_file_data("/home/inaki/Desktop/3d_engine/src/assets/cube.obj");
    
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
            break;
    }

}
// recibe un vector de tres dimensiones y devuelve un vector de dos, proyeccion ortografica
vec2_t project(vec3_t point){
    vec2_t projected_point = {
        .x = (fov_factor * point.x )/ (point.z),
        .y = (fov_factor * point.y )/ (point.z),
    };
    return projected_point;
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

    mesh.rotation.x += .01;
    mesh.rotation.y += .01;
    mesh.rotation.z += .01;

    int num_faces = array_length(mesh.faces);

    for (int i = 0; i < num_faces; i++){
        face_t mesh_face = mesh.faces[i];
        vec3_t face_vertices[3];
        face_vertices[0] = mesh.vertices[mesh_face.a-1];
        face_vertices[1] = mesh.vertices[mesh_face.b-1];
        face_vertices[2] = mesh.vertices[mesh_face.c-1];

        

        vec3_t transformed_vertices[3];

        for (int j = 0; j < 3; j++){
            vec3_t transformed_vertex = face_vertices[j];


            transformed_vertex = vec3_rotate_x(transformed_vertex, mesh.rotation.x);
            transformed_vertex = vec3_rotate_y(transformed_vertex, mesh.rotation.y);
            transformed_vertex = vec3_rotate_z(transformed_vertex, mesh.rotation.z);

            transformed_vertex.z += 5;
            //save the transformede vertex into the array of transforemd vertices
            transformed_vertices[j] = transformed_vertex;

        }

        vec3_t vector_a = transformed_vertices[0];
        vec3_t vector_b = transformed_vertices[1];
        vec3_t vector_c = transformed_vertices[2];

        vec3_t vector_ab = vec3_sub(vector_b, vector_a);
        vec3_t vector_ac = vec3_sub(vector_c , vector_a);
        vec3_normalize(&vector_ab);
        vec3_normalize(&vector_ac);
        //compute the face normal usign the cross product
        //vec3_t normal = vec3_cross(vector_ab, vector_ac);

        //fiind the vectoe between a point in the triangle and the camera
        vec3_t camera_ray = vec3_sub(camera_position, vector_a);
        
        //normalize the normal face vector
        vec3_t normal = vec3_cross(vector_ab, vector_ac);
        vec3_normalize(&normal);

        //calculate how aling is the normal with the camera with the dot product

        float dot_normal_camera = vec3_dot(normal, camera_ray); 

        if (dot_normal_camera < 0){
            continue;
        }
        

        triangle_t projected_triangle;
        
        //loop all three vertices to perform projection
        for (int j = 0; j < 3; j++){
            vec2_t projected_point = project(transformed_vertices[j]);


            //scale ad translate projected points to the middle of the screen
            projected_point.x += (window_width/2);
            projected_point.y += (window_height/2);
            
            projected_triangle.points[j] = projected_point;


        }
        //save the projected triangles in the array of triangles to render
        //triangles_to_render[i] = projected_triangle;
        array_push(triangles_to_render, projected_triangle);
        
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

    //int num_triangles = array_length(triangles_to_render);

    /*for (int i = 0; i < num_triangles; i++){
        triangle_t triangle = triangles_to_render[i];

        draw_rectangle(triangle.points[0].x, triangle.points[0].y, 3,3, 0xFFFFFF00);
        draw_rectangle(triangle.points[1].x, triangle.points[1].y, 3,3, 0xFFFFFF00);
        draw_rectangle(triangle.points[2].x, triangle.points[2].y, 3,3, 0xFFFFFF00);

          // Arista A-B
        /*draw_line(
            triangle.points[0].x,
            triangle.points[0].y,
            triangle.points[1].x,
            triangle.points[1].y,
            0xF0F0F0F0
        );

        // Arista B-C
        draw_line(
            triangle.points[1].x,
            triangle.points[1].y,
            triangle.points[2].x,
            triangle.points[2].y,
            0xF0F0F0F0
        );

        // Arista C-A
        draw_line(
            triangle.points[2].x,
            triangle.points[2].y,
            triangle.points[0].x,
            triangle.points[0].y,
            0xF0F0F0F0
        );*/

        /*draw_triangle(
            triangle.points[0].x, triangle.points[0].y, 
            triangle.points[1].x, triangle.points[1].y, 
            triangle.points[2].x, triangle.points[2].y, 
            0xFF0F00FF);

        draw_triangle(1000,200,300,400,500,600,0xF0FF0FF);
        
    }*/
    //SDL_SetRenderDrawColor(renderer, 100,100,100,100);
    //SDL_RenderClear(renderer);
    //draw_rectangle(500,200,200,350,0xFFFFFF);

    //clear the array of triangles to render after every loop
    draw_filled_triangle(100, 200, 300, 400, 500, 600, 0xFFFFFFFF);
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
