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
    uint16_t instruction_lowest_12bits = instruction & 0xFFF;
    uint8_t instruction_lowest_byte = instruction & 0xFF;
    uint8_t chip8_register_x = (instruction >> 8) & 0xF;
    uint8_t chip8_register_y = (instruction >> 4) & 0xF;
    uint8_t instruction_value_n = instruction & 0xF;

    uint8_t op_code = (instruction >> 12) & 0xF;
    switch (op_code)
    {
        case 0xD: // display
            decoded_instruction.instruction_id = CHIP8_DISPLAY_N_BYTE_SPRITE_AT_VX_VY_SETS_VF_IF_COLLISION;
            decoded_instruction.instruction_operands.instruction_display.register_x = chip8_register_x;
            decoded_instruction.instruction_operands.instruction_display.register_y = chip8_register_y;
            decoded_instruction.instruction_operands.instruction_display.value_n = instruction_value_n;
            break;
        case 0x0:
            switch (instruction)
            {
                case 0x00E0:
                    decoded_instruction.instruction_id = CHIP8_CLEAR_SCREEN;
                    break;
                case 0x00EE:
                    decoded_instruction.instruction_id = CHIP8_RETURN_FROM_SUBROUTINE;
                    break;
                default:
                    printf("Error: Instruction 0x%04" PRIX16 " not found.\n", instruction);
                    exit(EXIT_FAILURE);
            }
            break;
        case 0x1:
        case 0x2:
        case 0xA:
        case 0xB: // onnn
            switch (op_code)
            {
                case 0x1:
                    decoded_instruction.instruction_id = CHIP8_JUMP_TO_MEMORY_ADDRESS;
                break;
                case 0x2:
                    decoded_instruction.instruction_id = CHIP8_EXECUTE_SUBROUTINE_AT_MEMORY_ADDRESS;
                break;
                case 0xA:
                    decoded_instruction.instruction_id = CHIP8_SET_REGISTER_I_TO_MEMORY_ADDRESS;
                    break;
                case 0xB:
                    decoded_instruction.instruction_id = CHIP8_JUMP_TO_MEMORY_ADDRESS_PLUS_V0;
                    break;
            }
            decoded_instruction.instruction_operands.instruction_onnn.memory_address = instruction_lowest_12bits;
            break;
        case 0x3:
        case 0x4:
        case 0x6:
        case 0x7: 
        case 0xC: // oxkk
            switch (op_code)
            {
                case 0x3:
                    decoded_instruction.instruction_id = CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_EQUAL_BYTE;
                    break;
                case 0x4:
                    decoded_instruction.instruction_id = CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_NOT_EQUAL_BYTE;
                    break;
                case 0x6:
                    decoded_instruction.instruction_id = CHIP8_SET_VX_TO_BYTE;
                    break;
                case 0x7:
                    decoded_instruction.instruction_id = CHIP8_ADD_BYTE_TO_VX;
                    break;
                case 0xC:
                    decoded_instruction.instruction_id = CHIP8_SET_VX_TO_BITWISE_AND_OF_RANDOM_BYTE_AND_BYTE;
                    break;
            }
            decoded_instruction.instruction_operands.instruction_oxkk.register_x = chip8_register_x;
            decoded_instruction.instruction_operands.instruction_oxkk.byte_value = instruction_lowest_byte;
            break;
        case 0x5:
        case 0x9: // oxyn
            if (instruction_value_n != 0x0)
            {
                printf("Error: instruction 0x%" PRIX16, " not found.\n", instruction);
                exit(EXIT_FAILURE);
            }
            switch (op_code)
            {
                case 0x5:
                    decoded_instruction.instruction_id = CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_EQUAL_VY;
                    break;
                case 0x9:
                    decoded_instruction.instruction_id = CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_NOT_EQUAL_VY;
                    break;
            }
            decoded_instruction.instruction_operands.instruction_oxyn.register_x = chip8_register_x;
            decoded_instruction.instruction_operands.instruction_oxyn.register_y = chip8_register_y;
            break;
        case 0xE: // ox
            switch (instruction_lowest_byte)
            {
                case 0x9E:
                    decoded_instruction.instruction_id = CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_KEY_PRESSED;
                    break;
                case 0xA1:
                    decoded_instruction.instruction_id = CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_KEY_NOT_PRESSED;
                    break;
                default:
                    printf("Instruction 0x%04" PRIX16 " was not found.\n", instruction);
                    exit(EXIT_FAILURE);
            }
            decoded_instruction.instruction_operands.instruction_ox.register_x = chip8_register_x;
            break;
        case 0x8: // oxyn
            switch (instruction_value_n)
            {
                case 0x0:
                    decoded_instruction.instruction_id = CHIP8_SET_VX_TO_VY;
                    break;
                case 0x1:
                    decoded_instruction.instruction_id = CHIP8_SET_VX_TO_BITWISE_OR_WITH_VY;
                    break;
                case 0x2:
                    decoded_instruction.instruction_id = CHIP8_SET_VX_TO_BITWISE_AND_WITH_VY;
                    break;
                case 0x3:
                    decoded_instruction.instruction_id = CHIP8_SET_VX_TO_BITWISE_XOR_WITH_VY;
                    break;
                case 0x4:
                    decoded_instruction.instruction_id = CHIP8_ADD_VY_TO_VX_SET_VF_IF_CARRY;
                    break;
                case 0x5:
                    decoded_instruction.instruction_id = CHIP8_SUB_VY_FROM_VX_SET_VF_IF_BORROW;
                    break;
                case 0x6:
                    decoded_instruction.instruction_id = CHIP8_SHIFT_VX_RIGHT_SET_VF_TO_LEAST_SIGNIFICANT_BIT;
                    break;
                case 0x7:
                    decoded_instruction.instruction_id = CHIP8_SUB_VX_FROM_VY_SET_VF_IF_BORROW;
                    break;
                case 0xE:
                    decoded_instruction.instruction_id = CHIP8_SHIFT_VX_LEFT_SET_VF_TO_MOST_SIGNIFICANT_BIT;
                    break;
                default:
                    printf("Instruction 0x%04" PRIX16 " was not found.\n", instruction);
                    exit(EXIT_FAILURE);
            }
            decoded_instruction.instruction_operands.instruction_oxyn.register_x = chip8_register_x;
            decoded_instruction.instruction_operands.instruction_oxyn.register_y = chip8_register_y;
            break;
        case 0xF: // memory
            switch (instruction_lowest_byte)
            {
                case 0x7:
                    decoded_instruction.instruction_id = CHIP8_SET_VX_TO_DT;
                    break;
                case 0xA:
                    decoded_instruction.instruction_id = CHIP8_WAIT_FOR_KEY_PRESS_STORE_IN_VX;
                    break;
                case 0x15:
                    decoded_instruction.instruction_id = CHIP8_SET_DT_TO_VX;
                    break;
                case 0x18:
                    decoded_instruction.instruction_id = CHIP8_SET_ST_TO_VX;
                    break;
                case 0x1E:
                    decoded_instruction.instruction_id = CHIP8_SET_REGISTER_I_TO_REGISTER_I_PLUS_VX;
                    break;
                case 0x29:
                    decoded_instruction.instruction_id = CHIP8_SET_REGISTER_I_TO_LOCATION_OF_SPRITE_VX;
                    break;
                case 0x33:
                    decoded_instruction.instruction_id = CHIP8_SET_REGISTER_I_TO_BCD_VX;
                    break;
                case 0x55:
                    decoded_instruction.instruction_id = CHIP8_STORE_V0_THROUGH_VX_IN_MEMORY_STARTING_FROM_REGISTER_I;
                    break;
                case 0x65:
                    decoded_instruction.instruction_id = CHIP8_READ_V0_THROUGH_VX_IN_MEMORY_STARTING_FROM_REGISTER_I;
                    break;
                default:
                    printf("Error: instruction 0x%04" PRIX16 " was not found.\n", instruction);
                    exit(EXIT_FAILURE);
            }
            decoded_instruction.instruction_operands.instruction_memory.register_x = chip8_register_x;
            break;
        default:
            printf("Error: Instruction 0x%04" PRIX16 " not found.\n", instruction);
            exit(EXIT_FAILURE);
    }
    return decoded_instruction;
}

int execute_instruction(chip8_machine *machine, uint16_t chip8_instruction)
{
    return EXIT_SUCCESS;
}
