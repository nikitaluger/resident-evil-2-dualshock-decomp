extern u8 *gCdReg0;
extern u8 *gCdReg1;
extern u8 *gCdReg2;
extern u8 *gCdReg3;
extern s16 *D_800AD0C8;

s32 func_80088484(void) {
    u8 sp[4];

    if (*(u16 *)((u8 *)D_800AD0C8 + 0x1B8) == 0) {
        if (*(u16 *)((u8 *)D_800AD0C8 + 0x1BA) == 0) {
            *(u16 *)((u8 *)D_800AD0C8 + 0x180) = 0x3FFF;
            *(u16 *)((u8 *)D_800AD0C8 + 0x182) = 0x3FFF;
        }
    }
    *(u16 *)((u8 *)D_800AD0C8 + 0x1B0) = 0x3FFF;
    *(u16 *)((u8 *)D_800AD0C8 + 0x1B2) = 0x3FFF;
    *(u16 *)((u8 *)D_800AD0C8 + 0x1AA) = 0xC001;
    sp[2] = 0x80;
    sp[0] = 0x80;
    sp[3] = 0;
    sp[1] = 0;
    *gCdReg0 = 2;
    *gCdReg2 = sp[0];
    *gCdReg3 = sp[1];
    *gCdReg0 = 3;
    *gCdReg1 = sp[2];
    *gCdReg2 = sp[3];
    *gCdReg3 = 0x20;
    return 0;
}
