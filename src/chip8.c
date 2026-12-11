#include "chip8.h"
#include<stdint.h>

int initialize_machine(chip8 *machine)
{
    machine->program_counter = 0x200;
    return 0;
}

uint16_t fetch_instruction(chip8 *machine)
{
    uint8_t most_significant_byte = machine->memory[machine->program_counter];
    uint8_t least_significant_byte = machine->memory[machine->program_counter + 1];

    uint16_t instruction = 0;
    instruction |= (most_significant_byte << 8);
    instruction |= least_significant_byte;

    return instruction;
}
