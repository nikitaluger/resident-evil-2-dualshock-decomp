/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 enqueueCdCommand();

/* Enqueues a CD command callback with no argument block (argSize=0): forwards callback, args and param to enqueueCdCommand. */ void enqueueCdCommandSimple(s32 callback, s32 args, s32 param) {
    enqueueCdCommand(callback, args, 0, param);
}
