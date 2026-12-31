#include <stdint.h>
#include <stdlib.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include "chip8.h"

bool initialize_machine(chip8_machine *machine)
{
    if (machine == nullptr)
        return false;
    machine->program_counter = 0x200;
    return true;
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

bool is_memory_address_valid(uint16_t memory_address)
{
    if (memory_address < 0x200 || memory_address > 0xFFF)
        return false;
    return true;
}

bool is_register_valid(uint8_t register_id)
{
    if (register_id < 0x0 || register_id > 0xF)
        return false;
    return true;
}

bool decode_instruction(uint16_t instruction, chip8_decoded_instruction *decoded_instruction)
{
    if (decoded_instruction == nullptr)
        return false;

    uint16_t instruction_lowest_12bits = instruction & 0xFFF;
    uint8_t instruction_lowest_byte = instruction & 0xFF;
    uint8_t chip8_register_x = (instruction >> 8) & 0xF;
    uint8_t chip8_register_y = (instruction >> 4) & 0xF;
    uint8_t instruction_value_n = instruction & 0xF;

    uint8_t op_code = (instruction >> 12) & 0xF;
    switch (op_code)
    {
    case 0xD: // display
        decoded_instruction->instruction_id = CHIP8_DISPLAY_N_BYTE_SPRITE_AT_VX_VY_SETS_VF_IF_COLLISION;
        decoded_instruction->instruction_operands.instruction_display.register_x = chip8_register_x;
        decoded_instruction->instruction_operands.instruction_display.register_y = chip8_register_y;
        decoded_instruction->instruction_operands.instruction_display.value_n = instruction_value_n;
        break;
    case 0x0:
        switch (instruction)
        {
        case 0x00E0:
            decoded_instruction->instruction_id = CHIP8_CLEAR_DISPLAY;
            break;
        case 0x00EE:
            decoded_instruction->instruction_id = CHIP8_RETURN_FROM_SUBROUTINE;
            break;
        default:
            return false;
        }
        break;
    case 0x1:
    case 0x2:
    case 0xA:
    case 0xB: // onnn
        switch (op_code)
        {
        case 0x1:
            decoded_instruction->instruction_id = CHIP8_JUMP_TO_MEMORY_ADDRESS;
            break;
        case 0x2:
            decoded_instruction->instruction_id = CHIP8_EXECUTE_SUBROUTINE_AT_MEMORY_ADDRESS;
            break;
        case 0xA:
            decoded_instruction->instruction_id = CHIP8_SET_REGISTER_I;
            break;
        case 0xB:
            decoded_instruction->instruction_id = CHIP8_JUMP_TO_MEMORY_ADDRESS_PLUS_V0;
            break;
        }
        decoded_instruction->instruction_operands.instruction_onnn.memory_address = instruction_lowest_12bits;
        break;
    case 0x3:
    case 0x4:
    case 0x6:
    case 0x7:
    case 0xC: // oxkk
        switch (op_code)
        {
        case 0x3:
            decoded_instruction->instruction_id = CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_EQUAL_BYTE;
            break;
        case 0x4:
            decoded_instruction->instruction_id = CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_NOT_EQUAL_BYTE;
            break;
        case 0x6:
            decoded_instruction->instruction_id = CHIP8_SET_VX_TO_BYTE;
            break;
        case 0x7:
            decoded_instruction->instruction_id = CHIP8_ADD_BYTE_TO_VX;
            break;
        case 0xC:
            decoded_instruction->instruction_id = CHIP8_SET_VX_TO_RANDOM_BYTE_AND_BYTE;
            break;
        }
        decoded_instruction->instruction_operands.instruction_oxkk.register_x = chip8_register_x;
        decoded_instruction->instruction_operands.instruction_oxkk.byte_value = instruction_lowest_byte;
        break;
    case 0x5:
    case 0x9: // oxyn
        if (instruction_value_n != 0x0)
        {
            return false;
        }
        switch (op_code)
        {
        case 0x5:
            decoded_instruction->instruction_id = CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_EQUAL_VY;
            break;
        case 0x9:
            decoded_instruction->instruction_id = CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_NOT_EQUAL_VY;
            break;
        }
        decoded_instruction->instruction_operands.instruction_oxyn.register_x = chip8_register_x;
        decoded_instruction->instruction_operands.instruction_oxyn.register_y = chip8_register_y;
        break;
    case 0xE: // ox
        switch (instruction_lowest_byte)
        {
        case 0x9E:
            decoded_instruction->instruction_id = CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_KEY_PRESSED;
            break;
        case 0xA1:
            decoded_instruction->instruction_id = CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_KEY_NOT_PRESSED;
            break;
        default:
            return false;
        }
        decoded_instruction->instruction_operands.instruction_ox.register_x = chip8_register_x;
        break;
    case 0x8: // oxyn
        switch (instruction_value_n)
        {
        case 0x0:
            decoded_instruction->instruction_id = CHIP8_SET_VX_TO_VY;
            break;
        case 0x1:
            decoded_instruction->instruction_id = CHIP8_SET_VX_TO_BITWISE_OR_WITH_VY;
            break;
        case 0x2:
            decoded_instruction->instruction_id = CHIP8_SET_VX_TO_BITWISE_AND_WITH_VY;
            break;
        case 0x3:
            decoded_instruction->instruction_id = CHIP8_SET_VX_TO_BITWISE_XOR_WITH_VY;
            break;
        case 0x4:
            decoded_instruction->instruction_id = CHIP8_ADD_VY_TO_VX_SET_VF_CARRY;
            break;
        case 0x5:
            decoded_instruction->instruction_id = CHIP8_SUB_VY_FROM_VX_SET_VF_NOT_BORROW;
            break;
        case 0x6:
            decoded_instruction->instruction_id = CHIP8_SHIFT_VX_RIGHT_SET_VF_TO_LOWER_BIT;
            break;
        case 0x7:
            decoded_instruction->instruction_id = CHIP8_SUB_VX_FROM_VY_SET_VF_IF_BORROW;
            break;
        case 0xE:
            decoded_instruction->instruction_id = CHIP8_SHIFT_VX_LEFT_SET_VF_TO_HIGHER_BIT;
            break;
        default:
            return false;
        }
        decoded_instruction->instruction_operands.instruction_oxyn.register_x = chip8_register_x;
        decoded_instruction->instruction_operands.instruction_oxyn.register_y = chip8_register_y;
        break;
    case 0xF: // memory
        switch (instruction_lowest_byte)
        {
        case 0x7:
            decoded_instruction->instruction_id = CHIP8_SET_VX_TO_DT;
            break;
        case 0xA:
            decoded_instruction->instruction_id = CHIP8_WAIT_FOR_KEY_PRESS_STORE_IN_VX;
            break;
        case 0x15:
            decoded_instruction->instruction_id = CHIP8_SET_DT_TO_VX;
            break;
        case 0x18:
            decoded_instruction->instruction_id = CHIP8_SET_ST_TO_VX;
            break;
        case 0x1E:
            decoded_instruction->instruction_id = CHIP8_SET_REGISTER_I_PLUS_EQUAL_VX;
            break;
        case 0x29:
            decoded_instruction->instruction_id = CHIP8_SET_REGISTER_I_TO_LOCATION_OF_SPRITE_VX;
            break;
        case 0x33:
            decoded_instruction->instruction_id = CHIP8_SET_MEMORY_TO_BCD_VX_STARTING_FROM_REGISTER_I;
            break;
        case 0x55:
            decoded_instruction->instruction_id = CHIP8_STORE_V0_THROUGH_VX_STARTING_FROM_REGISTER_I;
            break;
        case 0x65:
            decoded_instruction->instruction_id = CHIP8_READ_V0_THROUGH_VX_STARTING_FROM_REGISTER_I;
            break;
        default:
            return false;
        }
        decoded_instruction->instruction_operands.instruction_memory.register_x = chip8_register_x;
        break;
    default:
        return false;
    }
    return true;
}

bool execute_instruction(chip8_machine *machine, chip8_decoded_instruction instruction)
{
    switch (instruction.instruction_id)
    {
    case CHIP8_CLEAR_DISPLAY:
        chip8_clear_display(machine);
        break;
    case CHIP8_SET_VX_TO_BYTE:
        chip8_set_vx_to_byte(
            machine,
            instruction.instruction_operands.instruction_oxkk.register_x,
            instruction.instruction_operands.instruction_oxkk.byte_value);
        break;
    case CHIP8_SET_VX_TO_VY:
        chip8_set_vx_to_vy(
            machine,
            instruction.instruction_operands.instruction_oxyn.register_x,
            instruction.instruction_operands.instruction_oxyn.register_y);
        break;
    default:
        return false;
    }
    return true;
}

uint8_t get_random_byte(void)
{
    srand(time(nullptr));
    return rand();
}

bool is_key_pressed(uint16_t keyboard, uint8_t key)
{
    if (!(key >= 0x0 && key <= 0xF))
        return false;
    
    return (keyboard & (1 << key)) != 0;
}

// CHIP-8 Instructions

bool chip8_clear_display(chip8_machine *machine)
{
    if (machine == nullptr)
        return false;
    memset(machine->display, 0, sizeof(machine->display));
    return true;
}

bool chip8_return_from_subroutine(chip8_machine *machine)
{
    if (machine == nullptr)
        return false;

    machine->program_counter = machine->stack[machine->stack_pointer];
    machine->stack_pointer--;
    return true;
}

bool chip8_jump_to_memory_address(chip8_machine *machine, uint16_t memory_address)
{
    if (machine == nullptr)
        return false;
    if (!is_memory_address_valid(memory_address))
        return false;

    machine->program_counter = memory_address;
    return true;
}

bool chip8_execute_subroutine_at_memory_address(chip8_machine *machine, uint16_t memory_address)
{
    if (machine == nullptr)
        return false;
    if (!is_memory_address_valid(memory_address))
        return false;

    machine->stack_pointer++;
    machine->stack[machine->stack_pointer] = machine->program_counter;
    machine->program_counter = memory_address;

    return true;
}

bool chip8_skip_next_instruction_if_vx_equal_byte(chip8_machine *machine, uint8_t register_vx, uint8_t byte_vale)
{
    if (machine == nullptr)
        return false;
    if (!is_register_valid(register_vx))
        return false;

    if (register_vx == byte_vale)
        machine->program_counter += 0x2;

    return true;
}

bool chip8_skip_next_instruction_if_vx_not_equal_byte(chip8_machine *machine, uint8_t register_vx, uint8_t byte_value)
{
    if (machine == nullptr)
        return false;
    if (!is_register_valid(register_vx))
        return false;
    
    if (register_vx != byte_value)
        machine->program_counter += 0x2;
    
    return true;
}

bool chip8_skip_next_instruction_if_vx_equal_vy(chip8_machine *machine, uint8_t register_vx, uint8_t register_vy)
{
    if (machine == nullptr)
        return false;
    if (!(is_register_valid(register_vx) && is_register_valid(register_vy)))
        return false;
    
    if (register_vx == register_vy)
        machine->program_counter += 0x2;
    
    return true;
}

bool chip8_add_byte_to_vx(chip8_machine *machine, uint8_t register_vx, uint8_t byte_value)
{
    if (machine == nullptr)
        return false;
    if (!is_register_valid(register_vx)) 
        return false;

    machine->registers[register_vx] += byte_value;
    return true;
}

bool chip8_set_vx_to_byte(chip8_machine *machine, uint8_t register_vx, uint8_t byte_value)
{
    if (machine == nullptr)
        return false;
    if (!is_register_valid(register_vx))
        return false;

    machine->registers[register_vx] = byte_value;
    return true;
}

bool chip8_set_vx_to_vy(chip8_machine *machine, uint8_t register_vx, uint8_t register_vy)
{
    if (machine == nullptr)
        return false;
    if (!is_register_valid(register_vx))
        return false;

    machine->registers[register_vx] = register_vy;
    return true;
}

bool chip8_set_vx_to_bitwise_vy(chip8_machine *machine, uint8_t register_vx, uint8_t register_vy, chip8_bitwise operation)
{
    if (machine == nullptr)
        return false;
    if (!(is_register_valid(register_vx) && is_register_valid(register_vy)))
        return false;
    
    switch (operation)
    {
        case CHIP8_BITWISE_OR:
            machine->registers[register_vx] |= machine->registers[register_vy];
            break;
        case CHIP8_BITWISE_AND:
            machine->registers[register_vx] &= machine->registers[register_vy];
            break;
        case CHIP8_BITWISE_XOR:
            machine->registers[register_vx] ^= machine->registers[register_vy];
            break;
        case CHIP8_BITWISE_SHR:
        {
            uint8_t shifted_out = machine->registers[register_vx] & 0x1;
            machine->registers[register_vx] >>= 1;
            machine->registers[0xF] = shifted_out;
            break;
        }
        case CHIP8_BITWISE_SHL:
        {
            uint8_t shifted_out = machine->registers[register_vx] >> 7;
            machine->registers[register_vx] <<= 1;
            machine->registers[0xF] = shifted_out;
            break;
        }
        default:
            return false;
    }
    return true;
}

bool chip8_add_vy_to_vx_set_vf_carry(chip8_machine *machine, uint8_t register_vx, uint8_t register_vy)
{
    if (machine == nullptr)
        return false;
    if (!(is_register_valid(register_vx) && is_register_valid(register_vy)))
        return false;
    
    uint16_t result = machine->registers[register_vx] + machine->registers[register_vy];
    if (result > 0xFF)
    {
        machine->registers[0xF] = 0x1;
    }
    else
    {
        machine->registers[0xF] = 0x1;
    }

    machine->registers[register_vx] = result;
    return true;
}

bool chip8_sub_registers_set_vf_not_borrow(chip8_machine *machine, uint8_t register_vx, uint8_t register_vy, chip8_sub_registers operation)
{
    if (machine == nullptr)
        return false;
    if (!(is_register_valid(register_vx) && is_register_valid(register_vy)))
        return false;
    
    switch (operation)
    {
        case CHIP8_SUB_VY_FROM_VX:
            if (machine->registers[register_vx] >= machine->registers[register_vy])
            {
                machine->registers[0xF] = 0x1;
            }
            else
            {
                machine->registers[0xF] = 0x0;
            }
            machine->registers[register_vx] -= machine->registers[register_vy];
            break;
        case CHIP8_SUB_VX_FROM_VY:
            if (machine->registers[register_vx] < machine->registers[register_vy])
            {
                machine->registers[0xF] = 1;
            }
            else
            {
                machine->registers[0xF] = 0;
            }
            machine->registers[register_vx] = machine->registers[register_vx] = machine->registers[register_vy] - machine->registers[register_vx];
            break;
        default:
            return false;
    }
    return true;
}

bool chip8_skip_next_instruction_if_vx_not_equal_vy(chip8_machine *machine, uint8_t register_vx, uint8_t register_vy)
{
    if (machine == nullptr)
        return false;
    if (!(is_register_valid(register_vx) && is_register_valid(register_vy)))
        return false;

    if (machine->registers[register_vx] != machine->registers[register_vy])
        machine->program_counter += 2;
    
    return true;
}

bool chip8_set_register_i(chip8_machine *machine, uint16_t memory_address)
{
    if (machine == nullptr)
        return false;
    if (!is_memory_address_valid(memory_address))
        return false;
    
    machine->index_register = memory_address;
    return true;
}

bool chip8_jump_to_memory_address_plus_v0(chip8_machine *machine, uint16_t memory_address)
{
    if (machine == nullptr)
        return false;
    if (!is_memory_address_valid(memory_address))
        return false;
    
    machine->program_counter = memory_address + machine->registers[0x0];
    return true;
}

bool chip8_set_vx_to_random_byte_and_byte(chip8_machine *machine, uint8_t register_vx, uint8_t byte_value)
{
    if (machine == nullptr)
        return false;
    if (!is_register_valid(register_vx))
        return false;

    uint8_t random_byte = get_random_byte();

    machine->registers[register_vx] = random_byte & byte_value;
    return true;
}

bool chip8_set_vx_to_dt(chip8_machine *machine, uint8_t register_vx)
{
    if (machine == nullptr)
        return false;
    if (!is_register_valid(register_vx))
        return false;
    
    machine->registers[register_vx] = machine->sound_timer;
    return true;
}

bool chip8_set_dt_to_vx(chip8_machine *machine, uint8_t register_vx)
{
    if (machine == nullptr)
        return false;
    if (!is_register_valid(register_vx))
        return false;

    machine->delay_timer = register_vx;
    return true;
}

bool chip8_set_st_to_vx(chip8_machine *machine, uint8_t register_vx)
{
    if (machine == nullptr)
        return false;
    if (!is_register_valid(register_vx))
        return false;
    
    machine->sound_timer = register_vx;
    return true;
}

bool chip8_set_register_i_plus_equal_vx(chip8_machine *machine, uint8_t register_vx)
{
    if (machine == nullptr)
        return false;
    if (!is_register_valid(register_vx))
        return false;
    
    machine->index_register += register_vx;
    return true;
}

bool chip8_set_register_i_to_bcd_vx(chip8_machine *machine, uint8_t register_vx)
{
    if (machine == nullptr)
        return false;
    if (!is_register_valid(register_vx))
        return false;

    uint8_t units = machine->registers[register_vx] % 10;
    uint8_t tens = (machine->registers[register_vx] / 10) % 10;
    uint8_t hundreds = (machine->registers[register_vx] / 10) / 10;

    uint8_t digits[3] = { hundreds, tens, units };

    for (size_t i = 0; i < 3; i++)
    {
        if (!is_memory_address_valid(machine->index_register + i))
            return false;
    }
     
    for (size_t i = 0; i < 3; i++)
    {
        machine->memory[machine->index_register + i] = digits[i];
    }
    return true;
}

bool chip8_store_v0_through_vx_starting_from_register_i(chip8_machine *machine, uint8_t register_vx)
{
    if (machine == nullptr)
        return false;
    if (!is_register_valid(register_vx))
        return false;

    for (size_t i = 0; i <= register_vx; i++)
    {
        if (!is_memory_address_valid(machine->index_register + i))
            return false;
    }

    for (size_t i = 0x0; i <= register_vx; i++)
    {
        machine->memory[machine->index_register + i] = machine->registers[i];
    }
    return true;
}

bool chip8_read_v0_through_vx_starting_from_register_i(chip8_machine *machine, uint8_t register_vx)
{
    if (machine == nullptr)
        return false;
    if (!is_register_valid(register_vx))
        return false;

    for (size_t i = 0; i <= register_vx; i++)
    {
        if (!is_memory_address_valid(machine->index_register + i))
            return false;
    }

    for (size_t i = 0; i <= register_vx; i++)
    {
        machine->registers[i] = machine->memory[machine->index_register + i];
    }
    return true;
}

bool chip8_skip_next_instruction_if_vx_key(chip8_machine *machine, uint8_t register_vx, chip8_keyboard_state key_state)
{
    if (machine == nullptr)
        return false;
    if (!is_register_valid(register_vx))
        return false;
    
    switch (key_state)
    {
        case CHIP8_KEY_PRESSED:
            if (is_key_pressed(machine->keyboard, machine->registers[register_vx]))
            {
                machine->program_counter += 2;
            }
            break;
        case CHIP8_KEY_NOT_PRESSED:
            if (!is_key_pressed(machine->keyboard, machine->registers[register_vx]))
            {
                machine->program_counter += 2;
            }
            break;
        default:
            return false;
    }

    return true;
}
