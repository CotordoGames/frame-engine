#include "input.h"
#include <SDL2/SDL.h>

bool current[KEY_COUNT];
bool previous[KEY_COUNT];

bool quitRequested = false;

void Input_Update(){
    for (int i = 0; i < KEY_COUNT; i++) {
        previous[i] = current[i];
    }
    
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
            quitRequested = true;
        }
    }
    const Uint8* state = SDL_GetKeyboardState(NULL);

    current[KEY_UP]     = state[SDL_SCANCODE_UP];
    current[KEY_DOWN]   = state[SDL_SCANCODE_DOWN];
    current[KEY_LEFT]   = state[SDL_SCANCODE_LEFT];
    current[KEY_RIGHT]  = state[SDL_SCANCODE_RIGHT];
    current[KEY_Z]      = state[SDL_SCANCODE_Z];
    current[KEY_X]      = state[SDL_SCANCODE_X];
    current[KEY_START]  = state[SDL_SCANCODE_ESCAPE];
    current[KEY_SELECT] = state[SDL_SCANCODE_LSHIFT];
}

bool keyIsDown(Key key){
    return current[key];
}

bool keyIsPressed(Key key){
    return current[key] && !previous[key];
}

bool keyIsReleased(Key key){
    return !current[key] && previous[key];
}

bool Input_QuitRequested() {
    return quitRequested;
}