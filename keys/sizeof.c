// name : sizeof.c
// date : 2026-11-28
// std  : C 23 standard
// desc : inspecting the size of input_event struct from linux/input.h

//---------------------------------- include header files -------------------------------
#include <linux/input.h>
#include <stdio.h>
#include <stdlib.h>

//--------------------------------------- main program ----------------------------------
int main(void) {
    puts("Inspecting the size of input_event struct");
    printf("Size : %zu\n", sizeof(struct input_event));
    return EXIT_SUCCESS;
}
