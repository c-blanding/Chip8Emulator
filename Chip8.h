//
// Created by id646 on 2/27/2026.
//





#pragma once
#include <array>
#include <cstdint>

    class Chip8 {
    public:
        Chip8();
        void loadROM(const char* filename);
        bool shouldDraw() const;
        void resetDrawFlag();
       const std::array<uint8_t, 64 * 32>& getDisplay() const;
        void cycle();
        void updateTimers();
        void setKey(uint8_t key, uint8_t state);


    private:
        std::array<uint8_t, 16> keypad{};
        uint16_t fetchOpcode() const;
        void decodeAndExecute(uint16_t opcode);
        bool drawFlag = false;


    private:
        std::array<uint8_t, 4096> memory{};
        std::array<uint8_t, 16> V{};
        std::array<uint16_t, 16> stack{};
        std::array<uint8_t, 64 * 32> display{};

        uint16_t I = 0;
        uint16_t pc = 0x200;
        uint8_t sp = 0;

        uint8_t delayTimer = 0;
        uint8_t soundTimer = 0;
    };


