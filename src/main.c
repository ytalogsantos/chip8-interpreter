#include<stdio.h>
#include<stdlib.h>
#include "chip8.h"
#include<inttypes.h>

int main(int argc, char *argv[])
{
    chip8_machine *machine1 = malloc(sizeof(chip8_machine));
    initialize_machine(machine1);
    
    free(machine1);
    return EXIT_SUCCESS;
}
