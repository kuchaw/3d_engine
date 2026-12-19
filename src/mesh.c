#include "mesh.h"
#include "array.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

mesh_t mesh = {
    .vertices = NULL,
    .faces = NULL,
    .rotation = { 0, 0, 0},
    .scale = { 1.0, 1.0, 1.0},
    .translation = { 0, 0, 0},
};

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
    { .a = 1 , .b = 2 , .c = 3, .color = 0xFFFF0000},
    { .a = 1 , .b = 3 , .c = 4, .color = 0xFFFF0000},
    //derecha
    { .a = 4 , .b = 3 , .c = 5, .color = 0xFF00FF00},
    { .a = 4 , .b = 5 , .c = 6, .color = 0xFF00FF00},
    //atras
    { .a = 6 , .b = 5 , .c = 7, .color = 0xFF0000FF},
    { .a = 6 , .b = 7 , .c = 8, .color = 0xFF0000FF},
    //izuqierda
    { .a = 8 , .b = 7 , .c = 2, .color = 0xFFFF00FF},
    { .a = 8 , .b = 2 , .c = 1, .color = 0xFFFF00FF},
    //arriba_push
    { .a = 2 , .b = 7 , .c = 5, .color = 0xFFFFFF00},
    { .a = 2 , .b = 5 , .c = 3, .color = 0xFFFFFF00},
    //abajo
    { .a = 6 , .b = 8 , .c = 1, .color = 0xFFF0F0F0},
    { .a = 6 , .b = 1 , .c = 4, .color = 0xFFF0F0F0}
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

        // Triangulate convex faces using the vertex index before each slash.
        if (line[0] == 'f' && (line[1] == ' ' || line[1] == '\t')) {
            face_t face = {0};
            int count = array_length(mesh.vertices);
            for (char* token = strtok(line + 1, " \t\r\n"); token;
                 token = strtok(NULL, " \t\r\n")) {
                char* end;
                long index = strtol(token, &end, 10);
                if (index < 0) index += count + 1;
                if (index < 1 || index > count || (*end && *end != '/')) break;

                if (!face.a) face.a = index;
                else if (!face.b) face.b = index;
                else {
                    face.c = index;
                    array_push(mesh.faces, face);
                    face.b = face.c;
                }
            }
        }
    }

    fclose(file);
}
