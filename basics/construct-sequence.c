// name : construct-sequence.c
// date : 2026-11-28
// std  : C 23 standard

//---------------------------------- include header files -------------------------------
#include <linux/input.h>
#include <stdio.h>
#include <stdlib.h>

static const char *typeName(unsigned int type) {
    if (type == EV_KEY)
        return "EV_KEY";
    if (type == EV_REL)
        return "EV_REL";
    if (type == EV_ABS)
        return "EV_ABS";
    if (type == EV_SYN)
        return "EV_SYN";
    return "OTHER";
}

//--------------------------------------- main program ----------------------------------

int main(void) {
    struct input_event events[] = {
        {.type = EV_KEY, .code = KEY_A, .value = 1},
        {.type = EV_SYN, .code = SYN_REPORT},
        {.type = EV_KEY, .code = KEY_A, .value = 0},
        {.type = EV_SYN, .code = SYN_REPORT},
        {.type = EV_REL, .code = REL_X, .value = 5},
        {.type = EV_REL, .code = REL_Y, .value = -3},
        {.type = EV_SYN, .code = SYN_REPORT}};

    size_t count = sizeof events / sizeof *events;

    for (size_t i = 0; i < count; ++i) {
        const struct input_event *event = &events[i];

        printf("%s  code=%u  value=%d\n",
               typeName(event->type),
               (unsigned int)event->code,
               event->value);

        if (event->type == EV_SYN && event->code == SYN_REPORT)
            puts("  [frame complete]");
    }

    return EXIT_SUCCESS;
}
