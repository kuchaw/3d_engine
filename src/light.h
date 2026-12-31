#ifndef LIGHT_H
#define LIGHT_H

#include "vector.h"
#include <stdint.h>

enum light_method {
    LIGHT_NONE,
    LIGHT_DIRECTIONAL,
    LIGHT_POINT
};

extern enum light_method light_method;

typedef struct {
    vec3_t direction; // normalized; points from the surface toward the light
    float intensity;  // usually 0.0f to 1.0f
} light_t;

typedef struct {
    vec3_t position;
} point_light_t;

uint32_t light_apply_intensity(uint32_t color, float intensity);

#endif