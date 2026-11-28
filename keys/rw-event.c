// name : rw-event.c
// date : 2026-11-28
// std  : C 23 standard
// desc : try read and write for different events;

//---------------------------------- include header files -------------------------------
#include <asm-generic/errno-base.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
//--------------------------------------- main program ----------------------------------
int main(int argc, char *argv[argc + 1]) {
    puts("Opening input event character device in non blocking mode...\n");
    if (argc != 2) {
        fprintf(stderr, "Usage : %s <path/to/input>\n", argv[0]);
        return 1;
    }
    struct stat st = {0};
    if (stat(argv[1], &st) == -1) {
        perror("stat failed");
        return 2;
    }
    if (!S_ISCHR(st.st_mode)) {
        fprintf(stderr, "Path : %s is not a valid character device\n", argv[1]);
        return 3;
    }
    // try reading the event;
    int fd = open(argv[1], O_RDONLY | O_NONBLOCK);
    if (fd == -1) {
        if (errno == EACCES) {
            fprintf(stderr, "You do not have access to read from %s\n", argv[1]);
        } else {
            perror("open failed");
        }
    } else {
        printf("Opened the character device : %s in read only mode, with fd = %d\n", argv[1], fd);
        close(fd);
    }
    errno = 0;
    fd = open(argv[1], O_WRONLY | O_NONBLOCK);
    if (fd == -1) {
        if (errno == EACCES) {
            fprintf(stderr, "You do not have access to write to %s\n", argv[1]);
            return 4;
        }
        perror("open failed");
        return 1;
    }
    printf("Opened the character device : %s in write only mode, with fd = %d\n", argv[1], fd);
    close(fd);

    return EXIT_SUCCESS;
}
