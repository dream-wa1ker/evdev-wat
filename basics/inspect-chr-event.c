// name : inspect-event.c
// date : 2026-11-28
// std  : C 23 standard
// desc : inspecting a evdev input event character device;

//---------------------------------- include header files -------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
// for stat.
#include <sys/sysmacros.h>
// for major, minor.

//--------------------------------------- main program ----------------------------------
int main(int argc, char *argv[argc + 1]) {
    if (argc != 2) {
        fprintf(stderr, "Usage : %s <path to character device>\n", argv[0]);
        return 1;
    }
    struct stat st_buf;
    if (stat(argv[1], &st_buf) == -1) {
        perror("stat failed");
        return 2;
    }

    if (!S_ISCHR(st_buf.st_mode)) {
        fprintf(stderr, "Device : %s is not a character device\n", argv[1]);
        return 3;
    }
    puts("Inspecting Input Character Device");
    printf("Path : %s\n", argv[1]);
    printf("Type : character device\n");
    printf("Major : %u\n", major(st_buf.st_rdev));
    printf("Minor : %u\n", minor(st_buf.st_rdev));
    return EXIT_SUCCESS;
}
