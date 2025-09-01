// Header file used for inizialization of needed libraries

#ifndef _MAIN_H_
#define _MAIN_H_

#define SDL_MAIN_HANDLED

#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
// #include <SDL3_mixer/SDL_mixer.h> <-- NOT OFFICIALY RELEASED YET
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_sound/SDL_sound.h> // <-- USED INSTEAD OF SDL_mixer

#define SDL_FLAGS (SDL_INIT_VIDEO | SDL_INIT_AUDIO)

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define WINDOW_TITLE "SDL_Game"
#define FRAME_RATE 120

#endif