#include "drawshit.h"
#include <string.h>  // memcmp
#include <stdlib.h>  // malloc, free
#include <SDL2/SDL.h>

uint16_t* pixels;

void DrawPixel(int x, int y, uint16_t color) {
    if (x < 0 || x >= SCREEN_WIDTH) return;
    if (y < 0 || y >= SCREEN_HEIGHT) return;
    pixels[y * SCREEN_WIDTH + x] = color;
}

void DrawImage(int x, int y, image* image) {
    for (int iy = 0; iy < image->height; iy++) {

        for (int ix = 0; ix < image->width; ix++) {

            //if (ix >= image->width || iy >= image->height) continue;
            if (image->data[iy * image->width + ix] == 0xFF0F) continue;

            DrawPixel(x + ix, y + iy, image->data[iy * image->width + ix]);
        }
    }
}

image* LoadImage(char* path) {
    FILE* fptr = fopen(path, "rb");
    if (!fptr) {
        return NULL;
    }
    char magic[4];

    fread(magic, 1, 4, fptr);
    
    if (memcmp(magic, "FEIF", 4) != 0) {
        fclose(fptr);
        return NULL;
    }

    uint16_t w, h;

    fread(&w, sizeof(uint16_t), 1, fptr);
    fread(&h, sizeof(uint16_t), 1, fptr);

    uint16_t* data = malloc(w * h * sizeof(uint16_t));
    if (fread(data, sizeof(uint16_t), w * h, fptr) != w * h) {
        free(data);
        fclose(fptr);
        return NULL;
    }

    image* img = malloc(sizeof(image));
    if (!img) {
        free(data);
        return NULL;
    }

    img->width = w;
    img->height = h;
    img->data = data;

    fclose(fptr);
    return img;
}

void drawLine(int16_t xa, int16_t ya, int16_t xb, int16_t yb, uint16_t color){
    // calculate line deltas; used somehow in an algorithm i found online
    int16_t dx = abs(xb - xa);
    int16_t dy = abs(yb - ya);

    int16_t sx = (xa < xb) ? 1 : -1;
    int16_t sy = (ya < yb) ? 1 : -1;

    int err = dx - dy;

    while(1){
        DrawPixel(xa, ya, color);

        if(xa == xb && ya == yb) break;

        int e2 = err * 2;

        if(e2 > -dy){
            err -= dy;
            xa += sx;
        }

        if(e2 < dx){
            err += dx;
            ya += sy;
        }
    }
}

void DrawTri(int16_t xa, int16_t ya, int16_t xb, int16_t yb, int16_t xc, int16_t yc, uint16_t color){
    drawLine(xa, ya, xb, yb, color);
    drawLine(xa, ya, xc, yc, color);
    drawLine(xb, yb, xc, yc, color);
}

indexed_image* LoadIndexedImage(char* path){
    FILE* fptr = fopen(path, "rb");
    if(!fptr) return NULL;

    char magic[4];

    fread(magic, 1, 4, fptr);
    
    if (memcmp(magic, "FECL", 4) != 0) {
        fclose(fptr);
        return NULL;
    }

    uint16_t w, h;

    fread(&w, sizeof(uint16_t), 1, fptr);
    fread(&h, sizeof(uint16_t), 1, fptr);

    if(!w || !h){
        fclose(fptr);
        return NULL;
    }

    size_t count = ((size_t)w * (size_t)h + 1) / 2;

    uint16_t palette[16];
    if (fread(palette, sizeof(uint16_t), 16, fptr) != 16) {
    fclose(fptr);
    return NULL;
    }

    uint8_t* data = malloc(count);
    if(!data){
        fclose(fptr);
        return NULL;
    }

    if (fread(data, 1, count, fptr) != count) {
        free(data);
        fclose(fptr);
        return NULL;
    }

    indexed_image* img = malloc(sizeof(indexed_image));
    if (!img) {
        free(data);
        fclose(fptr);
        return NULL;
    }

    img->width = w;
    img->height = h;
    img->data = data;
    memcpy(img->palette, palette, sizeof(palette));

    fclose(fptr);
    return img;
}

void DrawIndexedImage(int x, int y, indexed_image* img){
    for (int iy = 0; iy < img->height; iy++) {

        for (int ix = 0; ix < img->width; ix++) {
            int i = iy * img->width + ix;

            uint8_t byte = img->data[i >> 1];

            uint8_t index = (i & 1) ? (byte & 0x0F) : (byte >> 4);

            uint16_t color = img->palette[index];

            if (color == 0xFF0F) continue;

            DrawPixel(x + ix, y + iy, color);
        }
    }
}