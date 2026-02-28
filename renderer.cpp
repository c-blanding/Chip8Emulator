//
// Created by id646 on 2/27/2026.
//

#include "renderer.h"
Renderer::Renderer(int videoWidth, int videoHeight, int scale)
    : videoWidth(videoWidth), videoHeight(videoHeight), scale(scale) {
    SDL_Init(SDL_INIT_VIDEO);
    window = SDL_CreateWindow("Emulator",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        videoWidth * scale, videoHeight * scale, 0);
    renderer = SDL_CreateRenderer(window, -1, 0);
}

Renderer::~Renderer() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Renderer::draw(const uint8_t* display, int width, int height) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (display[y * width + x]) {
                SDL_Rect rect = { x * scale, y * scale, scale, scale };
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }

    SDL_RenderPresent(renderer);
}

bool Renderer::pollQuit() {
    SDL_Event e;
    while (SDL_PollEvent(&e))
        if (e.type == SDL_QUIT) return true;
    return false;
}