s32 MessPrint(s32 arg0, s32 arg1, void *arg2, s32 arg3);
extern s32 gMemCardText;
extern u16 D_801C42E4;
extern u16 D_801C42E6;
extern u8 *gSelectMenuWork;

/**
 * Animates the selection cursor in the memory-card menu: a bob counter moves one step between 0 and
 * 0xF and reverses direction at either end, and the matching hint message is printed at the derived
 * cursor position (the message offset table is chosen by the work flag at 0x11D4).
 */
void updateSelectMenuCursor(void) {
    u8 *work;
    s8 bob;

    work = gSelectMenuWork;
    bob = work[0x11D6] + work[0x11D7];
    work[0x11D6] = bob;
    if ((bob == 0xF) || (bob == 0)) {
        ((s8 *)work)[0x11D7] *= -1;
    }
    if (work[0x11D4] != 0) {
        MessPrint(0x16, ((s32)(work[0x11D6] << 0x18) >> 0x1B) + 0x24, (void *)((s32)&gMemCardText + D_801C42E6), 0x44002);
    } else {
        MessPrint(0x16, ((s32)(work[0x11D6] << 0x18) >> 0x1B) + 0x24, (void *)((s32)&gMemCardText + D_801C42E4), 0x44002);
    }
}
