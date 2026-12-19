#ifndef MESH_H
#define MESH_H

#include "vector.h"
#include "triangle.h"

#define N_CUBE_VERTICES 8
extern vec3_t cube_vertices[N_CUBE_VERTICES]; 
#define N_CUBE_FACES (6 * 2)
extern face_t cube_faces[N_CUBE_FACES]; 


//define a strucut of dynamic size meshes

typedef struct {
    vec3_t* vertices; //dynamic array of vertices
    face_t* faces; //dunamic array of faces
    vec3_t rotation; //roation in x,y,z  
    vec3_t scale;   //scaling
    vec3_t translation;
} mesh_t;

extern mesh_t mesh;

void load_cube_mesh_data(void);
void load_obj_file_data(char* filename);

#endif