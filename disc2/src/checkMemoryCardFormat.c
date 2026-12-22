/* identical to func_801C3B50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void testCardEvents(void);
s32 waitCardEvents(void);
s32 func_801C3DB8(s32);

/**
 * Tests whether the memory card in the given port is formatted by issuing up to three card-test
 * commands. Returns 0 on a successful card response, or the last card event/error code otherwise.
 */
s32 checkMemoryCardFormat(s32 port) {
    s32 tries;
    s32 event;

    tries = 3;
    testCardEvents();
    do {
        if (func_801C3DB8(port * 0x10) != 0) {
            event = waitCardEvents();
            if (event == 0) {
                return 0;
            }
        }
    } while (--tries != 0);
    return event;
}
