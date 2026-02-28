//
// Created by id646 on 2/27/2026.
//


#pragma once
#include <SDL.h>
#include <cstdint>

class Renderer {
public:
    Renderer(int videoWidth, int videoHeight, int scale);
    ~Renderer();

    void draw(const uint8_t* display, int width, int height);
    bool pollQuit();

private:
    int videoWidth;
    int videoHeight;
    int scale;

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
};



