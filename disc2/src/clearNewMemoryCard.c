/* identical to func_801C3D34 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void testMemCardEvents(void);
s32 startMemCardClearCommand(s32);
s32 waitMemCardEvent(void);

/**
 * Clears a newly detected/unformatted memory card on the given port by retrying the clear command up
 * to 10 times. Returns 0 on success or the last memory-card event status on failure.
 */
s32 clearNewMemoryCard(s32 port) {
    s32 attempts;
    s32 result;

    attempts = 10;
    result = 2;
    testMemCardEvents();
    do {
        if (startMemCardClearCommand(port * 0x10) != 0) {
            result = waitMemCardEvent();
            if (result == 0) {
                break;
            }
        }
    } while (--attempts != 0);
    return result;
}
