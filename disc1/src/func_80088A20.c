extern u8 *gCdReg0;
extern u8 *gCdReg3;
extern s32 *D_800AD0C4;
extern s32 *D_800AD0E8;
extern s32 *D_800AD0EC;
extern s32 *D_800AD0F0;
extern s32 *D_800AD0F4;
extern s32 *D_800AD0F8;

s32 func_80088A20(s32 arg0, s32 arg1) {
    volatile s32 sp0;

    *gCdReg0 = 0;
    *gCdReg3 = 0x80;
    *D_800AD0E8 = 0x21020843;
    *D_800AD0C4 = 0x1325;
    *D_800AD0EC |= 0x8000;
    *D_800AD0F0 = arg0;
    *D_800AD0F4 = arg1 | 0x10000;
    while ((*(volatile u8 *)gCdReg0 & 0x40) == 0) {
    }
    *D_800AD0F8 = 0x11400100;
    sp0 = *D_800AD0F8;
    return 0;
}
