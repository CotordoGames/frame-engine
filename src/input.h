#ifndef INPUT_H_
#define INPUT_H_
#include <stdbool.h>

typedef enum {
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_START,
    KEY_SELECT,
    KEY_Z,
    KEY_X,
    KEY_COUNT
} Key;

void Input_Update(); // call once per frame

bool Input_QuitRequested(); // check if we must assasinated le window

bool keyIsDown(Key key);
bool keyIsPressed(Key key);
bool keyIsReleased(Key key);

#endif