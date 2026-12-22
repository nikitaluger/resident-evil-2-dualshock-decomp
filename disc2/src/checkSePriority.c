/* identical to func_8005C92C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gSeChannel[];

/**
 * Returns nonzero when a sound-effect request should be rejected because the channel's current
 * priority is higher, or equal without the override flag.
 */
s32 checkSePriority(s32 channel, s32 priorityFlags) {
    s32 blocked;
    u32 requestedPriority;
    u8 currentPriority;

    currentPriority = *(gSeChannel + ((channel & 0xFF) * 2));
    requestedPriority = priorityFlags & 7;
    if (requestedPriority < currentPriority) {
        return 1;
    }
    blocked = 0;
    if (currentPriority == requestedPriority) {
        if (priorityFlags & 8) {
            blocked = 1;
        }
    }
    return blocked;
}


