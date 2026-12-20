#include<stdio.h>
#include<stdlib.h>
#include "chip8.h"
#include<inttypes.h>

int main(int argc, char *argv[])
{
    chip8_machine *machine1 = malloc(sizeof(chip8_machine));
    initialize_machine(machine1);

    machine1->memory[machine1->program_counter] = 0x00;
    machine1->memory[machine1->program_counter + 1] = 0xE0;
    
    uint16_t raw_instruction = fetch_instruction(machine1);
    chip8_decoded_instruction decoded_instruction = {0};

    if (!decode_instruction(raw_instruction, &decoded_instruction))
    {
        printf("Error: decoding failed.\n");
    }

    printf("Instruction: 0x%04" PRIX16 "\n", raw_instruction);
    
    if (decoded_instruction.instruction_id == 0)
    {
        printf("Operation: Clear display\n");
    }
    else
    {
        printf("Something went wrong\n");
    }
    
    free(machine1);
    return EXIT_SUCCESS;
}
