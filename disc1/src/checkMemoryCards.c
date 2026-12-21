s32 MessPrint();
s32 TaskSleep();
s16 getMemCardTextCenterX();
s32 checkMemoryCard();
extern char gMemCardText[];
extern u16 gMemCardTextOfs7;
extern u16 gMemCardTextOfs75;

/**
 * Displays the two-line "now checking memory card" message (text of messages 7 and 75, both centred on
 * message 75's width), waits two frames, then probes both memory-card slots. Returns a bitmask of the
 * slots that failed: bit 0 = slot 0, bit 1 = slot 1; memoryCardMenu uses it to pick a working card or
 * show an error.
 */
s32 checkMemoryCards(void) {
    s32 failMask;
    s32 slot1Fail;

    MessPrint(getMemCardTextCenterX(0x4B, 1), 0xB2, gMemCardTextOfs7 + gMemCardText, 0x4002);
    MessPrint(getMemCardTextCenterX(0x4B, 1), 0xC0, gMemCardTextOfs75 + gMemCardText, 0x4002);
    TaskSleep(2);
    failMask = checkMemoryCard(0) & 1;
    slot1Fail = checkMemoryCard(1) & 1;
    failMask |= slot1Fail * 2;
    return failMask;
}
