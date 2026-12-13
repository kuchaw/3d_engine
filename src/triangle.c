#include "triangle.h"
#include "display.h"

void int_swap(int* a, int*b){
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void fill_float_bottom_triangle(int x0, int y0, int x1, int y1, int x2, int y2){
    float inv_slope1 = (float)((x1 - x0) / (y1 - y0));
    float inv_slope2 = (float)((x2 - x0) / (y2 - y0));
    //start x_start from the start vertex
    float x_start = x0;
    float x_end = x0;
    //lopp all the scanlines from top to botoom
    for (int y = y0; y <= y2; y++){
        draw_line(x_start, y, x_end, y, 0xFFFFFFFF);
        x_start += inv_slope1;
        x_end += inv_slope2;

    }
}
    
/*void fill_float_top_triangle(x1, y1, Mx, My, x2, y2){

    }
*/

void draw_filled_triangle(int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color){
    if (y0 > y1){
        int_swap(&y0, &y1);
        int_swap(&x0, &x1);
    }
    if (y1 > y2){
        int_swap(&y1, &y2);
        int_swap(&x1, &x2);
    }
        if (y0 > y1){
        int_swap(&y0, &y1);
        int_swap(&x0, &x1);
    }
    //calucalte the (mx, my) coodinates

    int My = y1;
    int Mx = (((float)((x2 - x0) * (y1 - y0))) / (float)(y2 - y0)) + x0;

    //draw flat bottom triangle
    fill_float_bottom_triangle(x0, y0, x1, y1, My, Mx);
    //draw flat top triangle
    //fill_float_top_triangle(x1, y1, Mx, My, x2, y2);

}
