//
// Created by id646 on 2/27/2026.
//

#ifndef CHIP8EMULATOR_CHIP8_H
#define CHIP8EMULATOR_CHIP8_H

using namespace std;

#pragma once
#include <array>
#include <cstdint>

    class Chip8 {
    public:
        Chip8();
        void loadROM(const char* filename);
        void cycle();

    private:
        uint16_t fetchOpcode() const;
        void decodeAndExecute(uint16_t opcode);

    private:
        array<uint8_t, 4096> memory{};
        array<uint8_t, 16> V{};
        array<uint16_t, 16> stack{};
        array<uint8_t, 64 * 32> display{};

        uint16_t I = 0;
        uint16_t pc = 0x200;
        uint8_t sp = 0;

        uint8_t delayTimer = 0;
        uint8_t soundTimer = 0;
    };


#endif //CHIP8EMULATOR_CHIP8_H