#include "mesh.h"
#include "array.h"
#include <stdio.h>
#include <string.h>

mesh_t mesh = {0};

vec3_t cube_vertices[N_CUBE_VERTICES] = {
    { .x = -1 , .y = -1 , .z = -1 },
    { .x = -1 , .y =  1 , .z = -1 },
    { .x =  1 , .y =  1 , .z = -1 },
    { .x =  1 , .y = -1 , .z = -1 },
    { .x =  1 , .y =  1 , .z =  1 },
    { .x =  1 , .y = -1 , .z =  1 },
    { .x = -1 , .y =  1 , .z =  1 },
    { .x = -1 , .y = -1 , .z =  1 },
};

face_t cube_faces[N_CUBE_FACES] = {
    //frente
    { .a = 1 , .b = 2 , .c = 3 },
    { .a = 1 , .b = 3 , .c = 4 },
    //derecha
    { .a = 4 , .b = 3 , .c = 5 },
    { .a = 4 , .b = 5 , .c = 6 },
    //atras
    { .a = 6 , .b = 5 , .c = 7 },
    { .a = 6 , .b = 7 , .c = 8 },
    //izuqierda
    { .a = 8 , .b = 7 , .c = 2 },
    { .a = 8 , .b = 2 , .c = 1 },
    //arriba_push
    { .a = 2 , .b = 7 , .c = 5 },
    { .a = 2 , .b = 5 , .c = 3 },
    //abajo
    { .a = 6 , .b = 8 , .c = 1 },
    { .a = 6 , .b = 1 , .c = 4 }
};


void load_cube_mesh_data(void){
    for (int i = 0; i< N_CUBE_VERTICES; i++){
        vec3_t cube_vertex = cube_vertices[i];
        array_push(mesh.vertices, cube_vertex);
    }
    for (int i = 0; i < N_CUBE_FACES; i++){
        face_t cube_face = cube_faces[i];
        array_push(mesh.faces, cube_face);
    }
}
void load_obj_file_data(char* filename) {
    FILE* file = fopen(filename, "r");

    if (file == NULL) {
        fprintf(stderr, "Could not open %s\n", filename);
        return;
    }

    char line[1024];

    while (fgets(line, sizeof(line), file)) {

        // Read vertices
        if (strncmp(line, "v ", 2) == 0) {
            vec3_t vertex;

            if (sscanf(line, "v %f %f %f",
                       &vertex.x,
                       &vertex.y,
                       &vertex.z) == 3) {

                array_push(mesh.vertices, vertex);
            }
        }

        // Read triangular faces
        if (strncmp(line, "f ", 2) == 0) {
            face_t face;

            if (sscanf(line, "f %d %d %d",
                       &face.a,
                       &face.b,
                       &face.c) == 3) {

                array_push(mesh.faces, face);
            }
        }
    }

    fclose(file);
}