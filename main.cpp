#include "Chip8.h"
#include "renderer.h"
#include <SDL.h>

uint8_t mapKey(SDL_Keycode key) {
        switch (key) {
                case SDLK_1: return 0x1;
                case SDLK_2: return 0x2;
                case SDLK_3: return 0x3;
                case SDLK_4: return 0xC;
                case SDLK_q: return 0x4;
                case SDLK_w: return 0x5;
                case SDLK_e: return 0x6;
                case SDLK_r: return 0xD;
                case SDLK_a: return 0x7;
                case SDLK_s: return 0x8;
                case SDLK_d: return 0x9;
                case SDLK_f: return 0xE;
                case SDLK_z: return 0xA;
                case SDLK_x: return 0x0;
                case SDLK_c: return 0xB;
                case SDLK_v: return 0xF;
                default:     return 0xFF; // unmapped
        }
}

int main() {
        Chip8 chip8;
        Renderer renderer(64, 32, 10);
        chip8.loadROM("./roms/Keypad Test.ch8");
        uint32_t lastTime = SDL_GetTicks();
        bool running = true;

        while (running) {
                SDL_Event event;
                while (SDL_PollEvent(&event)) {
                        switch (event.type) {
                                case SDL_QUIT:
                                        running = false;
                                        break;
                                case SDL_KEYDOWN: {
                                        if (event.key.keysym.sym == SDLK_ESCAPE) { running = false; break; }
                                        uint8_t key = mapKey(event.key.keysym.sym);
                                        if (key != 0xFF) chip8.setKey(key, 1);
                                        break;
                                }
                                case SDL_KEYUP: {
                                        uint8_t key = mapKey(event.key.keysym.sym);
                                        if (key != 0xFF) chip8.setKey(key, 0);
                                        break;
                                }
                        }
                }
                uint32_t frameStart = SDL_GetTicks();
                for (int i = 0; i < 10; i++)
                        chip8.cycle();

                uint32_t now = SDL_GetTicks();
                if (now - lastTime >= 16) {
                        chip8.updateTimers();
                        lastTime = now;
                }

                if (chip8.shouldDraw()) {
                        renderer.draw(chip8.getDisplay().data(), 64, 32);
                        chip8.resetDrawFlag();
                }

                uint32_t frameTime = SDL_GetTicks() - frameStart;
                if (frameTime < 16)
                        SDL_Delay(16 - frameTime);
        }

        return 0;
}