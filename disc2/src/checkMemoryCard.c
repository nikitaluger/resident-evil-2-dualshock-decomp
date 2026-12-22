/* identical to func_801C3A98 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void testCardEvents(void);
s32 waitCardEvents(void);
s32 clearNewMemoryCard(s32);
s32 biosCardInfo(s32);

/**
 * Checks a memory card port by issuing a card command and polling its status with retries. Returns 0
 * on ready/success, 3 on timeout/error, or the polled status code.
 */
s32 checkMemoryCard(s32 port) {
    s32 count;
    s32 prevStatus;
    s32 status;

    count = 8;
    prevStatus = 0xFF;
    testCardEvents();
    do {
        if (biosCardInfo(port * 0x10) != 0) {
            status = waitCardEvents();
            if (status == 3) {
                return 3;
            }
            if (((status & 1) != 0) || (status != prevStatus)) {
                prevStatus = status;
            } else {
                break;
            }
        }
    } while (--count != 0);
    if (status == 2) {
        clearNewMemoryCard(port);
        status = 0;
    }
    return status;
}
