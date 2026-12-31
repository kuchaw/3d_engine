#ifndef LIGHT_H
#define LIGHT_H

#include "vector.h"
#include <stdint.h>

typedef struct {
    vec3_t direction; // normalized; points from the surface toward the light
    float intensity;  // usually 0.0f to 1.0f
} light_t;


uint32_t light_apply_intensity(uint32_t color, float intensity);

#endif