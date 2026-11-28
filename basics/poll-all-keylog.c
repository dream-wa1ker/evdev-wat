// name : poll-all-keylog.c
// date : 2026-11-28
// std  : C 23 standard

//---------------------------------- include header files -------------------------------

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/input.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

//--------------------------------------- main program ----------------------------------

int main(void) {
    DIR *dir = opendir("/dev/input");
    if (!dir) {
        perror("opendir");
        return 1;
    }

    size_t capacity = 0;
    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL) {
        if (strncmp(entry->d_name, "event", 5) == 0)
            capacity++;
    }

    struct pollfd *fds = calloc(capacity, sizeof *fds);
    if (!fds) {
        perror("calloc");
        closedir(dir);
        return 1;
    }

    rewinddir(dir);

    nfds_t count = 0;

    while ((entry = readdir(dir)) != NULL) {
        if (strncmp(entry->d_name, "event", 5) != 0)
            continue;

        char path[256];
        snprintf(path, sizeof path, "/dev/input/%s", entry->d_name);

        int fd = open(path, O_RDONLY | O_NONBLOCK);
        if (fd < 0) {
            perror(path);
            continue;
        }

        fds[count].fd = fd;
        fds[count].events = POLLIN;
        count++;
    }

    closedir(dir);

    if (count == 0) {
        fprintf(stderr, "No readable event devices\n");
        free(fds);
        return 1;
    }

    for (;;) {
        if (poll(fds, count, -1) < 0) {
            if (errno == EINTR)
                continue;
            perror("poll");
            break;
        }

        for (nfds_t i = 0; i < count; i++) {
            if (!(fds[i].revents & POLLIN))
                continue;

            struct input_event event;

            while (read(fds[i].fd, &event, sizeof event) == sizeof event) {
                if (event.type == EV_KEY && event.value == 0)
                    printf("key=%u value=%d\n",
                           event.code, event.value);
            }
        }
    }

    for (nfds_t i = 0; i < count; i++)
        close(fds[i].fd);

    free(fds);
    return 1;
}
