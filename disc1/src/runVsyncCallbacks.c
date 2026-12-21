extern volatile s32 vsyncCount;
extern void (*gVsyncCallbackTable[])(void);

/* Vsync callback dispatcher: increments vsyncCount and runs each non-null callback in gVsyncCallbackTable (up to 8 slots). Called once per VBlank. */ void runVsyncCallbacks(void) {
    s32 slot;

    vsyncCount++;
    for (slot = 0; slot < 8; slot++) {
        if (gVsyncCallbackTable[slot] != 0) {
            gVsyncCallbackTable[slot]();
        }
    }
}
