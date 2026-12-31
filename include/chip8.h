#ifndef CHIP8_H
#define CHIP8_H

#include<stdint.h>

struct chip8_machine
{
    uint8_t memory[4096];
    uint8_t registers[16]; // General purpose registers
    uint16_t stack[16];    // Used to store subroutine's return address
    uint16_t keyboard;
    uint8_t display[32][8];
    uint16_t index_register; // Used for memory addressing
    uint16_t program_counter;
    uint8_t stack_pointer;
    uint8_t delay_timer;
    uint8_t sound_timer;
};
typedef struct chip8_machine chip8_machine;

enum chip8_instruction_id
{
    CHIP8_CLEAR_DISPLAY,
    CHIP8_RETURN_FROM_SUBROUTINE,
    CHIP8_JUMP_TO_MEMORY_ADDRESS,
    CHIP8_EXECUTE_SUBROUTINE_AT_MEMORY_ADDRESS,
    CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_EQUAL_BYTE,
    CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_NOT_EQUAL_BYTE,
    CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_EQUAL_VY,
    CHIP8_SET_VX_TO_BYTE,
    CHIP8_ADD_BYTE_TO_VX,
    CHIP8_SET_VX_TO_VY,
    CHIP8_SET_VX_TO_BITWISE_OR_WITH_VY,
    CHIP8_SET_VX_TO_BITWISE_AND_WITH_VY,
    CHIP8_SET_VX_TO_BITWISE_XOR_WITH_VY,
    CHIP8_ADD_VY_TO_VX_SET_VF_CARRY,
    CHIP8_SUB_VY_FROM_VX_SET_VF_NOT_BORROW,
    CHIP8_SHIFT_VX_RIGHT_SET_VF_TO_LOWER_BIT,
    CHIP8_SUB_VX_FROM_VY_SET_VF_IF_BORROW,
    CHIP8_SHIFT_VX_LEFT_SET_VF_TO_HIGHER_BIT,
    CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_NOT_EQUAL_VY,
    CHIP8_SET_REGISTER_I,
    CHIP8_JUMP_TO_MEMORY_ADDRESS_PLUS_V0,
    CHIP8_SET_VX_TO_RANDOM_BYTE_AND_BYTE,
    CHIP8_DISPLAY_N_BYTE_SPRITE_AT_VX_VY_SETS_VF_IF_COLLISION,
    CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_KEY_PRESSED,
    CHIP8_SKIP_NEXT_INSTRUCTION_IF_VX_KEY_NOT_PRESSED,
    CHIP8_SET_VX_TO_DT,
    CHIP8_WAIT_FOR_KEY_PRESS_STORE_IN_VX,
    CHIP8_SET_DT_TO_VX,
    CHIP8_SET_ST_TO_VX,
    CHIP8_SET_REGISTER_I_PLUS_EQUAL_VX,
    CHIP8_SET_REGISTER_I_TO_LOCATION_OF_SPRITE_VX,
    CHIP8_SET_MEMORY_TO_BCD_VX_STARTING_FROM_REGISTER_I, // starting from I to I+2
    CHIP8_STORE_V0_THROUGH_VX_STARTING_FROM_REGISTER_I,
    CHIP8_READ_V0_THROUGH_VX_STARTING_FROM_REGISTER_I,
};
typedef enum chip8_instruction_id chip8_instruction_id;

enum chip8_bitwise
{
    CHIP8_BITWISE_AND,
    CHIP8_BITWISE_OR,
    CHIP8_BITWISE_XOR,
    CHIP8_BITWISE_SHL,
    CHIP8_BITWISE_SHR
};
typedef enum chip8_bitwise chip8_bitwise;

enum chip8_sub_registers
{
    CHIP8_SUB_VY_FROM_VX,
    CHIP8_SUB_VX_FROM_VY
};
typedef enum chip8_sub_registers chip8_sub_registers;

enum chip8_keyboard_state
{
    CHIP8_KEY_PRESSED,
    CHIP8_KEY_NOT_PRESSED
};
typedef enum chip8_keyboard_state chip8_keyboard_state;

struct chip8_decoded_instruction
{
    chip8_instruction_id instruction_id;
    union
    {
        struct
        {
            unsigned int register_x: 4;
            unsigned int register_y: 4;
            unsigned int value_n: 4;
        } instruction_display;
        struct
        {
            unsigned int register_x: 4;
        } instruction_memory;
        struct
        {
            unsigned int memory_address: 12;
        } instruction_onnn;
        struct
        {
            unsigned int register_x: 4;
            unsigned int byte_value: 8;
        } instruction_oxkk;
        struct
        {
            unsigned int register_x: 4;
            unsigned int register_y: 4;
        } instruction_oxyn;
        struct
        {
            unsigned int register_x: 4;
        } instruction_ox;
    } instruction_operands;
};
typedef struct chip8_decoded_instruction chip8_decoded_instruction;


bool initialize_machine(chip8_machine *machine);
bool start_chip8(chip8_machine *machine);
uint16_t fetch_instruction(chip8_machine *machine);
bool decode_instruction(uint16_t instruction, chip8_decoded_instruction *decoded_instruction);
bool execute_instruction(chip8_machine *machine, chip8_decoded_instruction instruction);
bool is_memory_address_valid(uint16_t memory_address);
bool is_register_valid(uint8_t register_id);

// CHIP8 Instructions

bool chip8_clear_display(chip8_machine *machine);
bool chip8_return_from_subroutine(chip8_machine *machine);
bool chip8_jump_to_memory_address(chip8_machine *machine, uint16_t memory_address);
bool chip8_execute_subroutine_at_memory_address(chip8_machine *machine, uint16_t memory_address);
bool chip8_skip_next_instruction_if_vx_equal_byte(chip8_machine *machine, uint8_t register_vx, uint8_t byte_value);
bool chip8_skip_next_instruction_if_vx_not_equal_byte(chip8_machine *machine, uint8_t register_vx, uint8_t byte_value);
bool chip8_skip_next_instruction_if_vx_equal_vy(chip8_machine *machine, uint8_t register_vx, uint8_t register_vy);
bool chip8_add_byte_to_vx(chip8_machine *machine, uint8_t register_vx, uint8_t byte_value);
bool chip8_set_vx_to_byte(chip8_machine *machine, uint8_t register_vx, uint8_t byte_value);
bool chip8_set_vx_to_vy(chip8_machine *machine, uint8_t register_vx, uint8_t register_vy);
bool chip8_set_vx_to_bitwise_vy(chip8_machine *machine, uint8_t register_vx, uint8_t register_vy, chip8_bitwise operation);
bool chip8_add_vy_to_vx_set_vf_carry(chip8_machine *machine, uint8_t register_vx, uint8_t register_vy);
bool chip8_sub_registers_set_vf_not_borrow(chip8_machine *machine, uint8_t register_vx, uint8_t register_vy, chip8_sub_registers operation);
bool chip8_skip_next_instruction_if_vx_not_equal_vy(chip8_machine *machine, uint8_t register_vx, uint8_t register_vy);
bool chip8_set_register_i(chip8_machine *machine, uint16_t memory_address);
bool chip8_jump_to_memory_address_plus_v0(chip8_machine *machine, uint16_t memory_address);
bool chip8_set_vx_to_random_byte_and_byte(chip8_machine *machine, uint8_t register_vx, uint8_t byte_value);
bool chip8_set_vx_to_dt(chip8_machine *machine, uint8_t register_vx);
bool chip8_set_dt_to_vx(chip8_machine *machine, uint8_t register_vx);
bool chip8_set_st_to_vx(chip8_machine *machine, uint8_t register_vx);
bool chip8_set_register_i_plus_equal_vx(chip8_machine *machine, uint8_t register_vx);
bool chip8_set_memory_to_bcd_vx_starting_from_register_i(chip8_machine *machine, uint8_t register_vx);
bool chip8_store_v0_through_vx_starting_from_register_i(chip8_machine *machine, uint8_t register_vx);
bool chip8_read_v0_through_vx_starting_from_register_i(chip8_machine *machine, uint8_t register_vx);
bool chip8_skip_next_instruction_if_vx_key(chip8_machine *machine, uint8_t register_vx, chip8_keyboard_state key_state);

#endif
