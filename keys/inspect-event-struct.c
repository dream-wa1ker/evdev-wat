// name : inspect-event-struct.c
// date : 2026-11-28
// std  : C 23 standard
// desc : inspecting the input event struct;

//---------------------------------- include header files -------------------------------
#include <linux/input-event-codes.h>
#include <linux/input.h>
// offsetof is present in stddef
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

//--------------------------------------- main program ----------------------------------
int main(void) {
    struct input_event event = {0};
    printf("Size of input event struct : %zu\n\n", sizeof(event));
    printf("Offset of 'input_event_sec' in struct : %zu\n", offsetof(struct input_event, input_event_sec));
    printf("Offset of 'input_event_usec' in struct : %zu\n", offsetof(struct input_event, input_event_usec));
    printf("Offset of 'type' in struct : %zu\n", offsetof(struct input_event, type));
    printf("Offset of 'code' in struct : %zu\n", offsetof(struct input_event, code));
    printf("Offset of 'value' in struct : %zu\n", offsetof(struct input_event, value));

    // writing to the structure;
    event.input_event_sec = 123;
    event.input_event_usec = 12345678;
    event.type = EV_KEY;
    event.code = KEY_A;
    event.value = 1;

    // as per the implementation, the structure is :
    // type : unsigned short
    // code : unsigned short
    // value : signed int;
    // input_event_sec, and input_event_usec are both struct timeval.tv_sec, and tv_usec respectively;

    printf("example: %lld.%06lld type=%u code=%u value=%d\n",
           (long long)event.input_event_sec,
           (long long)event.input_event_usec,
           (unsigned int)event.type,
           (unsigned int)event.code,
           event.value);

    return EXIT_SUCCESS;
}
