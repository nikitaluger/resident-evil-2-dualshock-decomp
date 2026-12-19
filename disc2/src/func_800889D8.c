/* identical to func_80088A20 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800AD070;
extern u8 *D_800AD07C;
extern s32 *D_800AD080;
extern s32 *D_800AD0A4;
extern s32 *D_800AD0A8;
extern s32 *D_800AD0AC;
extern s32 *D_800AD0B0;
extern s32 *D_800AD0B4;

s32 func_800889D8(s32 arg0, s32 arg1) {
    volatile s32 sp0;

    *D_800AD070 = 0;
    *D_800AD07C = 0x80;
    *D_800AD0A4 = 0x21020843;
    *D_800AD080 = 0x1325;
    *D_800AD0A8 |= 0x8000;
    *D_800AD0AC = arg0;
    *D_800AD0B0 = arg1 | 0x10000;
    while ((*(volatile u8 *)D_800AD070 & 0x40) == 0) {
    }
    *D_800AD0B4 = 0x11400100;
    sp0 = *D_800AD0B4;
    return 0;
}
