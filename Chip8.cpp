//
// Created by id646 on 2/27/2026.
//

#include "Chip8.h"
#include <fstream>
#include <cstdlib>
#include <ctime>


Chip8::Chip8() {
    static const uint8_t fontset[80] = {
        0xF0,0x90,0x90,0x90,0xF0, // 0
        0x20,0x60,0x20,0x20,0x70, // 1
        0xF0,0x10,0xF0,0x80,0xF0, // 2
        0xF0,0x10,0xF0,0x10,0xF0, // 3
        0x90,0x90,0xF0,0x10,0x10, // 4
        0xF0,0x80,0xF0,0x10,0xF0, // 5
        0xF0,0x80,0xF0,0x90,0xF0, // 6
        0xF0,0x10,0x20,0x40,0x40, // 7
        0xF0,0x90,0xF0,0x90,0xF0, // 8
        0xF0,0x90,0xF0,0x10,0xF0, // 9
        0xF0,0x90,0xF0,0x90,0x90, // A
        0xE0,0x90,0xE0,0x90,0xE0, // B
        0xF0,0x80,0x80,0x80,0xF0, // C
        0xE0,0x90,0x90,0x90,0xE0, // D
        0xF0,0x80,0xF0,0x80,0xF0, // E
        0xF0,0x80,0xF0,0x80,0x80  // F
    };

    for (int i = 0; i < 80; i++) {
        memory[i] = fontset[i];
    }

    srand(time(nullptr));

}

void Chip8::updateTimers() {
    if (delayTimer > 0) {
        delayTimer--;
    }
    if (soundTimer > 0) {
        soundTimer--;
    }
}

void Chip8::setKey(uint8_t key, uint8_t state) {
    keypad[key] = state;
}

void Chip8::loadROM(const char* filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file) return;


    std::streamsize size = file.tellg();
    if (size > memory.size() - 0x200)
        return;
    file.seekg(0, std::ios::beg);


    file.read(reinterpret_cast<char*>(&memory[0x200]), size);
}

uint16_t Chip8::fetchOpcode() const {
    return (memory[pc] << 8) | memory[pc + 1];
}

void Chip8::cycle() {
    uint16_t opcode = fetchOpcode();
    pc += 2;
    decodeAndExecute(opcode);
}

bool Chip8::shouldDraw() const {
    return drawFlag;
}

void Chip8::resetDrawFlag() {
    drawFlag = false;
}

const std::array<uint8_t, 64 * 32> &Chip8::getDisplay() const {
    return display;
}

void Chip8::decodeAndExecute(uint16_t opcode) {

    switch (opcode & 0xF000) {

        case 0x0000: {
            switch (opcode & 0x00FF) {

                case 0xE0: { // 00E0 - Clear display
                    display.fill(0);
                    drawFlag = true;
                    break;
                }

                case 0xEE: { // 00EE - Return
                    pc = stack[--sp];
                    break;
                }

            }
            break;
        }
        case 0xA000: {
            I = opcode & 0x0FFF;
            break;
        }

        case 0xB000: { // BNNN - Jump with offset
            pc = (opcode & 0x0FFF) + V[0];
            break;
        }
        case 0xC000: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t nn =  opcode & 0x00FF;
            V[x] = rand() & nn;
            break;
        }

        case 0xD000: {

            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            uint8_t height = opcode & 0x000F;

            uint8_t posX = V[x];
            uint8_t posY = V[y];

            V[0xF] = 0; // reset collision flag

            for (int row = 0; row < height; row++) {

                uint8_t spriteByte = memory[I + row];

                for (int col = 0; col < 8; col++) {

                    uint8_t spritePixel = (spriteByte >> (7 - col)) & 1;

                    if (spritePixel == 0)
                        continue;

                    int screenX = (posX + col) % 64;
                    int screenY = (posY + row) % 32;

                    if (screenX >= 64 || screenY >= 32) continue;

                    int index = screenY * 64 + screenX;

                    if (display[index] == 1)
                        V[0xF] = 1;

                    display[index] ^= 1;
                    drawFlag = true;
                }
            }

            break;
        }
        case 0xE000: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            switch (opcode & 0x00FF) {
                case 0x9E:
                    if (keypad[V[x]])
                    pc += 2;
                    break;

                case 0xA1:
                    if (!keypad[V[x]]) {
                        pc += 2;
                    }
                    break;
            }
            break;

        }

        case 0xF000: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            switch (opcode & 0x00FF) {
                case 0x0A: {
                    bool pressed = false;
                    for (int i = 0; i < 16; i++) {
                        if (keypad[i]) {
                            V[x] = i;
                            pressed = true;
                            break;
                        }
                    }
                    if (!pressed)
                        pc -= 2;
                    break;
                }

                case 0x1E: {
                    I += V[x];
                    break;
                }

                case 0x07:
                    V[x] = delayTimer;
                    break;
                case 0x18:
                    soundTimer = V[x];
                    break;
                case 0x15:
                    delayTimer = V[x];
                    break;
                case 0x29:
                    I = V[x] * 5;
                    break;

                case 0x33: {
                    uint8_t hundreds = V[x] / 100;
                    uint8_t tens = (V[x] / 10) % 10;
                    uint8_t ones = V[x] % 10;
                    memory[I] = hundreds;
                    memory[I + 1] = tens;
                    memory[I + 2] = ones;
                    break;
                }

                case 0x55:
                    for (int i = 0; i <= x; i++)
                        memory[I + i] = V[i];
                    break;

                case 0x65:
                    for (int i = 0; i <= x; i++)
                        V[i] = memory[I + i];
                    break;
            }
            break;
        }

        case 0x1000: {  // 1NNN - Jump
            pc = opcode & 0x0FFF;
            break;
        }

        case 0x2000: { // 2NNN - Call
            if (sp < stack.size()) {
                stack[sp++] = pc;
            }
            pc = opcode & 0x0FFF;
            break;
        }
        case 0x3000: {
            uint8_t x  = (opcode & 0x0F00) >> 8;
            uint8_t nn =  opcode & 0x00FF;
            if (V[x] == nn)
                pc += 2;
            break;
        }

        case 0x4000: {
            uint8_t x  = (opcode & 0x0F00) >> 8;
            uint8_t nn =  opcode & 0x00FF;
            if (V[x] != nn)
                pc += 2;
            break;
        }

        case 0x5000: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            if (V[x] == V[y])
                pc += 2;
            break;
        }

        case 0x6000: {  // 6XNN - Set Vx = NN
            uint8_t x  = (opcode & 0x0F00) >> 8;
            uint8_t nn =  opcode & 0x00FF;
            V[x] = nn;
            break;
        }

        case 0x7000: {  // 7XNN - Add NN to Vx
            uint8_t x  = (opcode & 0x0F00) >> 8;
            uint8_t nn =  opcode & 0x00FF;
            V[x] += nn;
            break;
        }

        case 0x8000: {  // arithmetic group
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;

            switch (opcode & 0x000F) {

                case 0x0:
                    V[x] = V[y];
                    break;

                case 0x1:
                    V[x] |= V[y];
                    break;

                case 0x2:
                    V[x] &= V[y];
                    break;

                case 0x3:
                    V[x] ^= V[y];
                    break;

                case 0x4: { // 8XY4 - Add with carry
                    uint16_t sum = V[x] + V[y];
                    V[0xF] = (sum > 255);
                    V[x] = sum & 0xFF;
                    break;
                }
                case 0x5: { //8XY5 Subtract VY from Vx with carry
                    uint16_t diff = V[x] - V[y];
                    V[0xF] = (V[x] >= V[y]);
                    V[x] = diff & 0xFF;
                    break;
                }

                case 0x6: // Shift right
                    V[0xF] = V[x] & 1;
                    V[x] = V[x] >> 1;
                    break;

                case 0x7: { //8XY7 Subtract VX from VY with carry
                    uint16_t diff = V[y] - V[x];
                    V[0xF] = (V[y] >= V[x]);
                    V[x] = diff & 0xFF;
                    break;
                }

                case 0xE: { // Shift left
                    V[0xF] = (V[x] & 0x80) >> 7;
                    V[x] = V[x] << 1;
                    break;
                }

            }
            break;
        }
        case 0x9000: { //Skip if x != y
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            if (V[x] != V[y])
                pc += 2;
            break;
        }




    }
}
