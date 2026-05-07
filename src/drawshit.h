#ifndef DRAWSHIT_H_
#define DRAWSHIT_H_
#include <stdint.h>
#include <stdio.h>
#include <math.h>

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

extern uint16_t* pixels;

typedef struct {
    uint16_t width;
    uint16_t height;
    uint16_t* data;
} image;
typedef struct {
    uint16_t width;
    uint16_t height;
    uint8_t* data;
    uint16_t palette[16];
} indexed_image;

void DrawPixel(int x, int y, uint16_t color);

void drawLine(int16_t xa, int16_t ya, int16_t xb, int16_t yb, uint16_t color);

void DrawImage(int x, int y, image* image);

void DrawIndexedImage(int x, int y, indexed_image* image);

image* LoadImage(char* path);

indexed_image* LoadIndexedImage(char* path);

void DrawTri(int16_t xa, int16_t ya, int16_t xb, int16_t yb, int16_t xc, int16_t yc, uint16_t color);

#endif //DRAWSHIT_H_
