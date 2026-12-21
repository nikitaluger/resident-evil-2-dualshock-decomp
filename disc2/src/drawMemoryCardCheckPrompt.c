/* identical to func_801C2DE8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 drawMessageText();
s32 taskSleep();
s16 getMessageCenterX();
s32 checkMemoryCard();
extern char gCardMesData[];
extern u16 D_801C4272;
extern u16 D_801C42FA;

/**
 * Draws the memory-card slot status prompt, waits two frames, then returns which card slots are
 * present as a bitmask (bit 0 = slot 0, bit 1 = slot 1).
 */
s32 drawMemoryCardCheckPrompt(void) {
    s32 slot0Present;
    s32 slot1Present;

    drawMessageText(getMessageCenterX(0x4B, 1), 0xB2, D_801C4272 + gCardMesData, 0x4002);
    drawMessageText(getMessageCenterX(0x4B, 1), 0xC0, D_801C42FA + gCardMesData, 0x4002);
    taskSleep(2);
    slot0Present = checkMemoryCard(0) & 1;
    slot1Present = checkMemoryCard(1) & 1;
    slot0Present |= slot1Present * 2;
    return slot0Present;
}
