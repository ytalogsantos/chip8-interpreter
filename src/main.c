#include<stdio.h>
#include<stdlib.h>
#include "chip8.h"
#include<inttypes.h>

int main(int argc, char *argv[])
{
    chip8_machine machine1 = {0};
    initialize_machine(&machine1);

    machine1.memory[machine1.program_counter] = 0x8B;
    machine1.memory[machine1.program_counter + 1] = 0xC0;
    
    for (;;)
    {
        chip8_decoded_instruction instruction = {0};
        
        if (!decode_instruction(fetch_instruction(&machine1), &instruction))
        {
            printf("Error: Decoding failed.\n");
            break;
        }

        printf("Instruction: %d\n", instruction.instruction_id);
        printf("Stack pointer: %d\n", machine1.stack_pointer);

        if (execute_instruction(&machine1, instruction)) break;

        printf("Something went wrong.\n");
        break;
        
    }

    return EXIT_SUCCESS;
}
