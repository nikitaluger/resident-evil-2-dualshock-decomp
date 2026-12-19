/* identical to func_80051884 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800E86F7;
extern u8 D_800D41E9;
extern s32 D_800CE590;
extern s32 D_800EAD4C;
extern s32 D_800CFB2C;
extern s32 D_800CFB90;
extern s32 D_800CFB94;
extern s8 D_800CFBB5;
extern s8 D_800CFBB6;
extern s8 D_800D5BB8;
extern s8 D_800DF300;
extern s32 D_800DF344;

u32 func_8005185C(u8 *pItem) {
    D_800D41E9 = D_800E86F7 = *pItem;
    D_800CE590 = D_800EAD4C;
    if ((D_800CFB2C & 0x40) != 0 && D_800E86F7 == 0x1E) {
        *(s16 *)(pItem + 2) = 2;
    }
    if ((pItem[7] & 1) != 0) {
        D_800CFBB5 = 6;
        D_800CFBB6 = 0;
        return 1;
    }
    D_800D5BB8 = 2;
    D_800DF300 = 1;
    D_800DF344 = D_800CFB94;
    D_800CFB90 |= 0x8000;
    return 0;
}
