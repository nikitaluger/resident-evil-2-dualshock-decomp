/* identical to setActorFlagBit in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void setBitFlag(s32 arg0, u32 arg1);
extern s32 gGameStatusFlag;
extern s16 gStageNo[];

/* Sets the bit named by the actor's flag byte (0x1CE) in the current cut's stage flag word: base 0x30 normally, or 0x40 once the stage is 3 or later or the game carries the 0x02000000 status bit. */ void setActorFlagBit(void *arg0) {
    s16 *flagBase;

    if (gStageNo[0] >= 3) {
        flagBase = &gStageNo[0] + 0x40;
        setBitFlag((s32) flagBase, *(u8 *) ((u8 *) arg0 + 0x1CE));
    } else if (gGameStatusFlag & 0x02000000) {
        flagBase = &gStageNo[0] + 0x40;
        setBitFlag((s32) flagBase, *(u8 *) ((u8 *) arg0 + 0x1CE));
    } else {
        flagBase = &gStageNo[0] + 0x30;
        setBitFlag((s32) flagBase, *(u8 *) ((u8 *) arg0 + 0x1CE));
    }
}
