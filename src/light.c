#include "light.h"


uint32_t light_apply_intensity(uint32_t color, float intensity) {
    if (intensity < 0) {
        intensity = 0;
    }
    if (intensity > 1) {
        intensity = 1;
    }

    uint32_t alpha = color & 0xFF000000;
    uint32_t red = (color >> 16) & 0xFF; 
    uint32_t green = (color >> 8) & 0xFF;
    uint32_t blue = color & 0xFF;

    red = red * intensity;
    green = green * intensity;
    blue = blue * intensity;

    return alpha | (red << 16) | (green << 8) | blue;
}

enum light_method light_method = LIGHT_DIRECTIONAL;