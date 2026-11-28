#include <ctype.h>
#include <fcntl.h>
#include <linux/input.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

typedef struct {
    const char *normal;
    const char *shifted;
} KeyEntry;

static const KeyEntry keymap[KEY_MAX + 1] = {
    [KEY_A] = {"a", "A"},
    [KEY_B] = {"b", "B"},
    [KEY_C] = {"c", "C"},
    [KEY_D] = {"d", "D"},
    [KEY_E] = {"e", "E"},
    [KEY_F] = {"f", "F"},
    [KEY_G] = {"g", "G"},
    [KEY_H] = {"h", "H"},
    [KEY_I] = {"i", "I"},
    [KEY_J] = {"j", "J"},
    [KEY_K] = {"k", "K"},
    [KEY_L] = {"l", "L"},
    [KEY_M] = {"m", "M"},
    [KEY_N] = {"n", "N"},
    [KEY_O] = {"o", "O"},
    [KEY_P] = {"p", "P"},
    [KEY_Q] = {"q", "Q"},
    [KEY_R] = {"r", "R"},
    [KEY_S] = {"s", "S"},
    [KEY_T] = {"t", "T"},
    [KEY_U] = {"u", "U"},
    [KEY_V] = {"v", "V"},
    [KEY_W] = {"w", "W"},
    [KEY_X] = {"x", "X"},
    [KEY_Y] = {"y", "Y"},
    [KEY_Z] = {"z", "Z"},

    [KEY_1] = {"1", "!"},
    [KEY_2] = {"2", "@"},
    [KEY_3] = {"3", "#"},
    [KEY_4] = {"4", "$"},
    [KEY_5] = {"5", "%"},
    [KEY_6] = {"6", "^"},
    [KEY_7] = {"7", "&"},
    [KEY_8] = {"8", "*"},
    [KEY_9] = {"9", "("},
    [KEY_0] = {"0", ")"},

    [KEY_MINUS] = {"-", "_"},
    [KEY_EQUAL] = {"=", "+"},
    [KEY_LEFTBRACE] = {"[", "{"},
    [KEY_RIGHTBRACE] = {"]", "}"},
    [KEY_BACKSLASH] = {"\\", "|"},
    [KEY_SEMICOLON] = {";", ":"},
    [KEY_APOSTROPHE] = {"'", "\""},
    [KEY_GRAVE] = {"`", "~"},
    [KEY_COMMA] = {",", "<"},
    [KEY_DOT] = {".", ">"},
    [KEY_SLASH] = {"/", "?"},
    [KEY_SPACE] = {" ", " "},

    [KEY_ENTER] = {"[ENTER]", NULL},
    [KEY_ESC] = {"[ESC]", NULL},
    [KEY_TAB] = {"[TAB]", NULL},
    [KEY_BACKSPACE] = {"[BACKSPACE]", NULL},
    [KEY_LEFTCTRL] = {"[CTRL] + ", NULL},
    [KEY_RIGHTCTRL] = {"[CTRL] + ", NULL},
    [KEY_LEFTALT] = {"[ALT] + ", NULL},
    [KEY_RIGHTALT] = {"[ALT] + ", NULL},
    [KEY_LEFTMETA] = {"[SUPER] + ", NULL},
    [KEY_RIGHTMETA] = {"[SUPER] + ", NULL},
    [KEY_CAPSLOCK] = {"[CAPSLOCK]", NULL},

    [KEY_F1] = {"[F1]", NULL},
    [KEY_F2] = {"[F2]", NULL},
    [KEY_F3] = {"[F3]", NULL},
    [KEY_F4] = {"[F4]", NULL},
    [KEY_F5] = {"[F5]", NULL},
    [KEY_F6] = {"[F6]", NULL},
    [KEY_F7] = {"[F7]", NULL},
    [KEY_F8] = {"[F8]", NULL},
    [KEY_F9] = {"[F9]", NULL},
    [KEY_F10] = {"[F10]", NULL},
    [KEY_F11] = {"[F11]", NULL},
    [KEY_F12] = {"[F12]", NULL},

    [KEY_UP] = {"[UP]", NULL},
    [KEY_DOWN] = {"[DOWN]", NULL},
    [KEY_LEFT] = {"[LEFT]", NULL},
    [KEY_RIGHT] = {"[RIGHT]", NULL},
};

const char *translate_key(int keycode, bool left_shift,
                          bool right_shift, bool caps_on) {
    bool keycode_outbound = keycode < 0 || keycode > KEY_MAX;
    if (keycode_outbound)
        return NULL;

    const KeyEntry *e = &keymap[keycode];
    if (!e->normal)
        return NULL;

    bool is_letter = e->shifted &&
                     isalpha((unsigned char)e->normal[0]);

    bool is_shift = left_shift || right_shift;
    bool use_shifted = e->shifted &&
                       (is_shift ^ (caps_on && is_letter));

    return use_shifted ? e->shifted : e->normal;
}

int main(int argc, char **argv) {
    if (argc < 2 || argc > 3 ||
        (argc == 3 &&
         strcmp(argv[2], "--log") != 0 &&
         strcmp(argv[2], "-l") != 0)) {
        fprintf(stderr, "Usage: %s /dev/input/eventN [--log|-l]\n",
                argv[0]);
        return EXIT_FAILURE;
    }

    bool logging = argc == 3;
    bool left_shift = false;
    bool right_shift = false;
    bool caps_on = false;

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    FILE *logfile = NULL;

    if (logging) {
        const char *home = getenv("HOME");
        char path[4096];

        if (!home) {
            fprintf(stderr, "HOME is not set\n");
            close(fd);
            return EXIT_FAILURE;
        }

        int length = snprintf(path, sizeof path,
                              "%s/.logarity.txt", home);

        if (length < 0 || (size_t)length >= sizeof path) {
            fprintf(stderr, "Log path is too long\n");
            close(fd);
            return EXIT_FAILURE;
        }

        logfile = fopen(path, "a");
        if (!logfile) {
            perror("fopen");
            close(fd);
            return EXIT_FAILURE;
        }
    }

    struct input_event ev;
    ssize_t bytes;
    int status = EXIT_SUCCESS;

    while ((bytes = read(fd, &ev, sizeof ev)) == sizeof ev) {
        if (ev.type != EV_KEY)
            continue;

        if (ev.code == KEY_LEFTSHIFT) {
            left_shift = ev.value != 0;
            continue;
        }

        if (ev.code == KEY_RIGHTSHIFT) {
            right_shift = ev.value != 0;
            continue;
        }

        if (ev.code == KEY_CAPSLOCK) {
            if (ev.value == 1)
                caps_on = !caps_on;
            continue;
        }

        if (ev.value != 1 && ev.value != 2)
            continue;

        const char *text = translate_key(
            ev.code, left_shift, right_shift, caps_on);
        if (!text)
            continue;

        time_t seconds = (time_t)ev.input_event_sec;
        struct tm *time_info = localtime(&seconds);
        char timestamp[32];

        if (!time_info ||
            strftime(timestamp, sizeof timestamp,
                     "%Y-%m-%d %H:%M:%S", time_info) == 0) {
            fprintf(stderr, "Could not format event time\n");
            status = EXIT_FAILURE;
            break;
        }

        long long hundredths =
            (long long)ev.input_event_usec / 10000;

        fprintf(stdout, "[%s.%02lld] : %s\n",
                timestamp, hundredths, text);
        fflush(stdout);

        if (logfile) {
            fprintf(logfile, "[%s.%02lld] : %s\n",
                    timestamp, hundredths, text);
            fflush(logfile);
        }
    }

    if (bytes == -1) {
        perror("read");
        status = EXIT_FAILURE;
    } else if (bytes != 0 && bytes != (ssize_t)sizeof ev) {
        fprintf(stderr, "Incomplete input event: %zd bytes\n", bytes);
        status = EXIT_FAILURE;
    }

    if (logfile && fclose(logfile) == EOF) {
        perror("fclose");
        status = EXIT_FAILURE;
    }

    if (close(fd) == -1) {
        perror("close");
        status = EXIT_FAILURE;
    }

    return status;
}
