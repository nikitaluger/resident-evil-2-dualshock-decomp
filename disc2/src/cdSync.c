/* identical to func_8008AC04 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 getDsCmdCount(void); /* matched callee */
s32 dsSystemStatus(s32); /* matched callee */
/**
 * Returns the CD subsystem sync state. If the drive reports ready but queued CD commands remain,
 * reports busy (2) instead.
 */
s32 cdSync(void) {
    s32 status;
    s32 result;

    status = dsSystemStatus(0);
    result = status;
    if (status == 1) {
        result = status;
        if (getDsCmdCount() > 0) {
            result = 2;
        }
    }
    return result;
}
