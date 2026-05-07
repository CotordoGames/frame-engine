#include "framemath.h"

float lerp(float a, float b, float t) {
    return a + t * (b - a);
}

float tween(float a, float b, float t){
    if(a < b){
        a += t;
        if(a > b) a = b;
    } else if(a > b){
        a -= t;
        if(a < b) a = b;
    }
    return a;
}