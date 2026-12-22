/* identical to func_801C2CDC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 drawMessageText(s32 arg0, s32 arg1, void *arg2, s32 arg3);
extern s32 gCardMesData;
extern u16 D_801C42E8;
extern u16 D_801C42EA;
extern u8 *gSaveScreenWork;

/** Updates the memory-card prompt bounce offset and draws the current prompt message with a blinking vertical bob. */
void drawMemoryCardBlinkPrompt(void) {
    u8 *work;
    s8 bounce;

    work = gSaveScreenWork;
    bounce = work[0x11D6] + work[0x11D7];
    work[0x11D6] = bounce;
    if ((bounce == 0xF) || (bounce == 0)) {
        ((s8 *)work)[0x11D7] *= -1;
    }
    if (work[0x11D4] != 0) {
        drawMessageText(0x16, ((s32)(work[0x11D6] << 0x18) >> 0x1B) + 0x24, (void *)((s32)&gCardMesData + D_801C42EA), 0x44002);
    } else {
        drawMessageText(0x16, ((s32)(work[0x11D6] << 0x18) >> 0x1B) + 0x24, (void *)((s32)&gCardMesData + D_801C42E8), 0x44002);
    }
}
