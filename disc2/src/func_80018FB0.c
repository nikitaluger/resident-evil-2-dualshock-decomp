/* identical to func_80018FB0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void setBitFlag(s32 arg0, u32 arg1);
extern s32 gStatusFlag;
extern s16 gStageNo[];

void func_80018FB0(void *arg0) {
    s16 *var_a0;

    if (gStageNo[0] >= 3) {
        var_a0 = &gStageNo[0] + 0x40;
        setBitFlag((s32) var_a0, *(u8 *) ((u8 *) arg0 + 0x1CE));
    } else if (gStatusFlag & 0x02000000) {
        var_a0 = &gStageNo[0] + 0x40;
        setBitFlag((s32) var_a0, *(u8 *) ((u8 *) arg0 + 0x1CE));
    } else {
        var_a0 = &gStageNo[0] + 0x30;
        setBitFlag((s32) var_a0, *(u8 *) ((u8 *) arg0 + 0x1CE));
    }
}
