// name : first-reader.c
// date : 2026-11-28
// std  : C 23 standard
// desc : the first evdev reader, for an arbitrary event;

//---------------------------------- include header files -------------------------------
#include <asm-generic/errno-base.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/input.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
//--------------------------------------- main program ----------------------------------
int main(int argc, char *argv[argc + 1]) {
    if (argc != 2) {
        fprintf(stderr, "Usage : %s /path/to/character/device\n", argv[0]);
        return EXIT_FAILURE;
    }
    struct stat st_buf = {0};
    if (stat(argv[1], &st_buf) == -1) {
        perror("stat failed");
        return EXIT_FAILURE;
    }
    if (!S_ISCHR(st_buf.st_mode)) {
        fprintf(stderr, "Path : %s is not a character device\n", argv[1]);
        return EXIT_FAILURE;
    }
    const char *device = argv[1];
    // try opening the device in read mode;
    int fd = open(device, O_RDONLY);
    if (fd == -1) {
        if (errno == EACCES) {
            fprintf(stderr, "You do not have permission to access the character device : %s\n", device);
            return EXIT_FAILURE;
        }
        perror("open failed");
        return EXIT_FAILURE;
    }

    // if it is opened, then try reading from the device, to the event struct;
    struct input_event event = {0};
    while (true) {
        ssize_t bytes = read(fd, &event, sizeof(event));
        if (bytes == -1) {
            perror("read failed");
            close(fd);
            return EXIT_FAILURE;
        }

        if (bytes == 0) {
            fprintf(stderr, "read before any bytes arrived\n");
            close(fd);
            return EXIT_FAILURE;
        }

        if (bytes != (ssize_t)sizeof(event)) {
            fprintf(stderr, "Unexpected record size : %zd bytes\n", bytes);
            close(fd);
            return EXIT_FAILURE;
        }
        printf("time=%lld.%06lld type=%u code=%u value=%d\n",
               (long long)event.input_event_sec,
               (long long)event.input_event_usec,
               (unsigned int)event.type,
               (unsigned int)event.code,
               event.value);
    }
    close(fd);
    return EXIT_SUCCESS;
}
