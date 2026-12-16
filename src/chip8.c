#include<stdint.h>
#include<stdlib.h>
#include<inttypes.h>
#include<stdio.h>
#include "chip8.h"

int initialize_machine(chip8_machine *machine)
{
    machine->program_counter = 0x200;
    return 0;
}

uint16_t fetch_instruction(chip8_machine *machine)
{
    uint8_t most_significant_byte = machine->memory[machine->program_counter];
    uint8_t least_significant_byte = machine->memory[machine->program_counter + 1];

    uint16_t instruction = 0;
    instruction |= (most_significant_byte << 8);
    instruction |= least_significant_byte;
    
    machine->program_counter += 2;
    
    return instruction;
}

chip8_decoded_instruction decode_instruction(uint16_t instruction)
{
    chip8_decoded_instruction decoded_instruction;

    uint8_t op_code = (instruction >> 12) & 0xF;
    switch (op_code)
    {
        case 0x0:
            switch (instruction)
            {
                case 0x00E0:
                       
            }
        case 0x1:
        case 0x2:
        case 0xA:
        case 0xB:
            uint16_t instruction_lowest_12bits = instruction & 0xF;
            decoded_instruction.instruction_operands.instruction_onnn.memory_address = instruction_lowest_12bits;
            break;
    }

    // uint8_t chip8_register_x = 0; // The register whose value is to be set
    // chip8_register_x = (instruction >> 8) & 0xF;

    // uint8_t chip8_register_y = 0;
    // chip8_register_y = (instruction >> 4) & 0xF;

    // uint8_t chip8_operation = 0;
    // chip8_operation = instruction & 0xF;

    return decoded_instruction;
}

int execute_instruction(chip8_machine *machine, uint16_t chip8_instruction)
{
    return EXIT_SUCCESS;
}
