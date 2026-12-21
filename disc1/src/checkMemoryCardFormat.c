void testSpuEvents(void);
s32 waitSpuTransferComplete(void);
s32 memCardBiosSyscall(s32);

/* Checks a memory card's format: runs three attempts of a BIOS memory-card read, waiting for SPU transfer completion between attempts, and returns success if any succeeds. */ s32 checkMemoryCardFormat(s32 cardSlot) {
    s32 attempt;
    s32 ok;

    attempt = 3;
    testSpuEvents();
    do {
        if (memCardBiosSyscall(cardSlot * 0x10) != 0) {
            ok = waitSpuTransferComplete();
            if (ok == 0) {
                return 0;
            }
        }
    } while (--attempt != 0);
    return ok;
}
