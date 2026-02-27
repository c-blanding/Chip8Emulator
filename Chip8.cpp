//
// Created by id646 on 2/27/2026.
//

#include "Chip8.h"

uint16_t Chip8::fetchOpcode() const {
    return (memory[pc] << 8) | memory[pc + 1];
}

void Chip8::cycle() {
    uint16_t opcode = fetchOpcode();
    pc += 2;
    decodeAndExecute(opcode);
}

void Chip8::decodeAndExecute(uint16_t opcode) {

    switch (opcode & 0xF000) {

        case 0x1000: {  // 1NNN - Jump
            pc = opcode & 0x0FFF;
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

                case 0x4: { // 8XY4 - Add with carry
                    uint16_t sum = V[x] + V[y];
                    V[0xF] = (sum > 255);
                    V[x] = sum & 0xFF;
                    break;
                }
            }
            break;
        }
    }
}