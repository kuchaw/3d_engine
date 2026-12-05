#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include "display.h"
#include "vector.h"
#include "mesh.h"

triangle_t triangles_to_render[N_MESH_FACES]; 

bool is_running = false;
float fov_factor = 200;
vec3_t camera_position = { .x = 0, .y = 0, .z = -5};
vec3_t cube_rotation = { .x = 0, .y = 0, .z = 0};
int previous_frame_time = 0;
// se inicializa la ventana de sdl y se chequean si hay errores

// el color buffer define un espacio de memoria en el que se van a guardar los datos de los colores de los pixeles
//buffer_texture crea la textura que despues era utilizada para dibujar en la pantalla
void setup(void){
    color_buffer = (uint32_t*) malloc(sizeof(uint32_t)* window_width*window_height);

    color_buffer_texture = SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING, window_width, window_height);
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
        .x = fov_factor * point.x / (.2 * point.z),
        .y = fov_factor * point.y / (.2 * point.z),
    };
    return projected_point;
} 
// la funcion render coor buffer toma loz pixeles en el buffer de colores y los subre a una textura sdl en la que luego se van 
// a mostrar en pantalla


void draw_line(int x0, int y0, int x1, int y1, uint32_t color){
    int delta_x = (x1 - x0);
    int delta_y = (y1 - y0);

    int side_length = abs(delta_x) >= abs(delta_y) ? abs(delta_x) : abs(delta_y);

    float x_inc = delta_x / (float)side_length;
    float y_inc = delta_y / (float)side_length;

    float current_x = x0;
    float current_y = y0;

    for (int i = 0; i <= side_length; i++){
        draw_pixel(round(current_x), round(current_y), color);
        current_x += x_inc;
        current_y += y_inc;
        
    }


}

void update(void){
    //define el tiempo del delay, time_to_wait es 
    int time_to_wait = FRAME_TARGET_TIME - (SDL_GetTicks() - previous_frame_time);
    
    if (time_to_wait > 0 && time_to_wait <= FRAME_TARGET_TIME){
        SDL_Delay(time_to_wait);
    }


    previous_frame_time = SDL_GetTicks();

    for (int i = 0; i < N_MESH_FACES; i++){
        face_t mesh_face = mesh_faces[i];
        vec3_t face_vertices[3];
        face_vertices[0] = mesh_vertices[mesh_face.a-1];
        face_vertices[1] = mesh_vertices[mesh_face.b-1];
        face_vertices[2] = mesh_vertices[mesh_face.c-1];

        triangle_t projected_triangle;

        for (int j = 0; j < 3; j++){
            vec3_t transformed_vertex = face_vertices[j];


            transformed_vertex = vec3_rotate_x(transformed_vertex, cube_rotation.x);
            transformed_vertex = vec3_rotate_y(transformed_vertex, cube_rotation.y);
            transformed_vertex = vec3_rotate_z(transformed_vertex, cube_rotation.z);

            transformed_vertex.z -= camera_position.z;


            //project the current vertex
            vec2_t projected_point = project(transformed_vertex);


            //scale ad translate projected points to the middle of the screen
            projected_point.x += (window_width/2);
            projected_point.y += (window_height/2);
            
            projected_triangle.points[j] = projected_point;


        }
        //save the projected triangles in the array of triangles to render
        triangles_to_render[i] = projected_triangle;
        
    }

    cube_rotation.x += .01;
    cube_rotation.y += .01;
    cube_rotation.z += .01;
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

    for (int i = 0; i < N_MESH_FACES; i++){
        triangle_t triangle = triangles_to_render[i];

          // Arista A-B
        draw_line(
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
        );
        
        draw_rectangle(triangle.points[0].x, triangle.points[0].y, 3,3, 0xFFFFFF00);
        draw_rectangle(triangle.points[1].x, triangle.points[1].y, 3,3, 0xFFFFFF00);
        draw_rectangle(triangle.points[2].x, triangle.points[2].y, 3,3, 0xFFFFFF00);
    }
    //SDL_SetRenderDrawColor(renderer, 100,100,100,100);
    //SDL_RenderClear(renderer);
    //draw_rectangle(500,200,200,350,0xFFFFFF);
    render_color_buffer();
    clear_color_buffer(0x000000);
    SDL_RenderPresent(renderer);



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
    return 0;
}
