# evdev

The linux input subsystem, and it's generic interface to read, write input events.

### identification of a device

The input events and device linkage are exposed in 3 diff levels:

- `/dev` : a device block / character device like `/dev/input/event2`, where input events are exposed, with ACLs doing the permission management, in this case, the user groups.

- `/proc` : running processes, where we can find the input bus, and list the devices connected from `/proc/bus/input/devices` (this is a file)

- `/sys` : sys filesystem, to figure out what kernal device metadata corresponds to each event node @ `/dev/input`, keeping the fact in mind that the character device names can change;

i.e, in one boot, `event3` was the USB keyboard, exposing the character interface for events from wireless keyboard, on another boot, `event3` my represent something else, a completely different device
