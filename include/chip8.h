#ifndef CHIP8_H
#define CHIP8_H

#include<stdint.h>

struct chip8
{
    uint8_t memory[4096];
    uint8_t registers[16]; // General purpose registers
    uint16_t stack[16];    // Used to store subroutine's return address
    uint8_t keyboard[4][4];
    uint8_t display[32][8];
    uint16_t index_register; // Used for memory addressing
    uint16_t program_counter;
    uint8_t stack_pointer;
    uint8_t delay_timer;
    uint8_t sound_timer;
};

typedef struct chip8 chip8;

int initialize_machine(chip8 *machine);
int start_chip8(chip8 *machine);
uint16_t fetch_instruction(chip8 *machine);

#endif
