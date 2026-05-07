#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <stdlib.h>
#include <stdio.h>
#include "drawshit.h"
#include "input.h"
#include "framemath.h"


float px = 0;
float py = 0;
float pvx = 0;
float pvy = 0;
float angle = 0;

Uint32 frameTime;

indexed_image* imgptr;

image* factory;

void PlayerInput(){

    pvx = tween(pvx, (keyIsDown(KEY_RIGHT) - keyIsDown(KEY_LEFT)) * 2.50, 0.1f);
    //pvy = tween(pvy, keyIsDown(KEY_DOWN) - keyIsDown(KEY_UP), 0.05f);
    if(py == 224 && keyIsPressed(KEY_Z)){
        pvy = -8;
    }

    if(py < 224){
        pvy += 0.5;
    } else if(py > 224 && !keyIsPressed(KEY_Z)){
        pvy = 0;
        py -= py - 224;
    }

    px += pvx;
    py += pvy;
}

int main(void) {

    imgptr = LoadIndexedImage("cubon.bin");
    factory = LoadImage("flower.bin");

    if (imgptr == NULL) {
        printf("failed to load image\n");
        return 1;
    }

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("EAT SHIT", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1440, 1080, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);

    SDL_Texture* tex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ABGR4444, SDL_TEXTUREACCESS_STREAMING, SCREEN_WIDTH, SCREEN_HEIGHT);

    pixels = malloc(SCREEN_WIDTH * SCREEN_HEIGHT * sizeof(uint16_t));
    if (!pixels) { return 1; } // fail safe

    int running = 1;
    while (running) {
        Input_Update();

        if (Input_QuitRequested()) {
            running = 0;
        }
        
        Uint32 start = SDL_GetTicks();

        // draw something
        for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) pixels[i] = 0xF111; // black

        PlayerInput();

        for(size_t i = 0; i < sizeof(imgptr->palette); i++){
            if(i != 0){
                imgptr->palette[i] = rand();
            }
        }

        //drawLine(160, 0, px + 8, py + 8, 0xFFFF);
        //DrawTri(0, 0, 320, 0, px + 8, py + 8, 0xFFFF);

        DrawImage((px/2), 0, factory);
        DrawIndexedImage(px, py, imgptr);

        SDL_UpdateTexture(tex, NULL, pixels, SCREEN_WIDTH * sizeof(uint16_t));
        SDL_RenderClear(renderer);


        //preserver the aspect of the rendertexture
        int winW, winH;
        SDL_GetWindowSize(window, &winW, &winH);
        int renderH = winH;
        int renderW = (winH * 4) / 3;

        if(renderW > winW){
            renderW = winW;
            renderH = (winW * 3) / 4;
        }

        int offX = (winW - renderW) / 2;
        int offY = (winH - renderH) / 2;

        SDL_Rect dest = {offX, offY, renderW, renderH};

        SDL_RenderCopy(renderer, tex, NULL, &dest);
        SDL_RenderPresent(renderer);
        frameTime = SDL_GetTicks() - start;
        if (frameTime < 16)
            SDL_Delay(16 - frameTime);
    }


    // happens on quit, or at least whenever the main loop finishes
    SDL_DestroyTexture(tex);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    free(pixels);
    SDL_Quit();
    return 0;
}