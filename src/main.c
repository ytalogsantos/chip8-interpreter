#include<stdio.h>
#include<stdlib.h>
#include "chip8.h"
#include<inttypes.h>

int main(int argc, char *argv[])
{
    chip8_machine *machine1 = malloc(sizeof(chip8_machine));
    initialize_machine(machine1);

    machine1->memory[machine1->program_counter] = 0xA2;
    machine1->memory[machine1->program_counter + 1] = 0xF0;
    
    uint16_t raw_instruction = fetch_instruction(machine1);
    chip8_decoded_instruction decoded_instruction = decode_instruction(raw_instruction);

    printf("Instruction: 0x%04" PRIX16 "\n", raw_instruction);
    
    if (decoded_instruction.instruction_id == 19)
    {
        printf("Operation: Set I to nnn\n");
    }
    else
    {
        printf("Something went wrong\n");
    }
    
    free(machine1);
    return EXIT_SUCCESS;
}
