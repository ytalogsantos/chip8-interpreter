#include<stdio.h>
#include<stdlib.h>
#include "chip8.h"


int main(int argc, char *argv[])
{
    chip8 *machine1 = malloc(sizeof(chip8));
    initialize_machine(machine1);

    return EXIT_SUCCESS;
}
