#include "vector.h"
#include <math.h>


float vec2_lenght(vec2_t v){
    return sqrt(v.x * v.x + v.y * v.y);
};


float vec3_lenght(vec3_t v){
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
};




vec3_t vec3_rotate_x(vec3_t v, float angle){
    vec3_t rotated_vector = {
        .x = v.x,
        .y = v.y * cos(angle) - v.z * sin(angle),
        .z = v.y * sin(angle) + v.z * cos(angle)
    };
    return rotated_vector;
}


vec3_t vec3_cross(vec3_t a, vec3_t b){
    vec3_t result = {
        .x = a.y * b.z - a.z * b.y,
        .y = a.z * b.x - a.x * b.z,
        .z = a.x * b.y - a.y * b.x
    };
    return result;
}

vec3_t vec3_sub(vec3_t a, vec3_t b){
    vec3_t result = {
        .x = a.x - b.x,
        .y = a.y - b.y,
        .z = a.z - b.z
    };
    return result;
}

float vec2_dot(vec2_t a, vec2_t b){
    return (a.x * b.x) + (a.y * b.y);
}



void vec2_normalize(vec2_t* v){
    float lenght = sqrt(v->x * v->x + v->y * v->y);
    v->x /= lenght;
    v->y /= lenght;
}

float vec3_dot(vec3_t a, vec3_t b){
    return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}

vec3_t vec3_rotate_y(vec3_t v, float angle){
    vec3_t rotated_vector = {
        .x = v.x * cos(angle) - v.z * sin(angle),
        .y = v.y,
        .z = v.x * sin(angle) + v.z * cos(angle)
    };
    return rotated_vector;
}


vec3_t vec3_rotate_z(vec3_t v, float angle){
    vec3_t rotated_vector = {
        .x = v.x * cos(angle) - v.y * sin(angle),
        .y = v.x * sin(angle) + v.y * cos(angle),
        .z = v.z
    };
    return rotated_vector;
}



void vec3_normalize(vec3_t* v){
    float lenght = sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x /= lenght;
    v->y /= lenght;
    v->z /= lenght;
}


vec3_t vec3_add(vec3_t a, vec3_t b){
    return (vec3_t){a.x + b.x, a.y + b.y, a.z + b.z};
}

vec3_t vec3_mul(vec3_t v, float factor){
    return (vec3_t){v.x * factor, v.y * factor, v.z * factor};
}




//implemntation of vector conversion funciron

vec4_t vec4_from_vec3(vec3_t v){
    vec4_t result = { v.x, v.y, v.z, 1.0};
    return result;
}

vec3_t vec3_from_vec4(vec4_t v){
    vec3_t result = { v.x, v.y, v.z};
    return result;
}