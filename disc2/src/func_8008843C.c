/* identical to func_80088484 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800AD070;
extern u8 *D_800AD074;
extern u8 *D_800AD078;
extern u8 *D_800AD07C;
extern s16 *D_800AD084;

s32 func_8008843C(void) {
    u8 sp[4];

    if (*(u16 *)((u8 *)D_800AD084 + 0x1B8) == 0) {
        if (*(u16 *)((u8 *)D_800AD084 + 0x1BA) == 0) {
            *(u16 *)((u8 *)D_800AD084 + 0x180) = 0x3FFF;
            *(u16 *)((u8 *)D_800AD084 + 0x182) = 0x3FFF;
        }
    }
    *(u16 *)((u8 *)D_800AD084 + 0x1B0) = 0x3FFF;
    *(u16 *)((u8 *)D_800AD084 + 0x1B2) = 0x3FFF;
    *(u16 *)((u8 *)D_800AD084 + 0x1AA) = 0xC001;
    sp[2] = 0x80;
    sp[0] = 0x80;
    sp[3] = 0;
    sp[1] = 0;
    *D_800AD070 = 2;
    *D_800AD078 = sp[0];
    *D_800AD07C = sp[1];
    *D_800AD070 = 3;
    *D_800AD074 = sp[2];
    *D_800AD078 = sp[3];
    *D_800AD07C = 0x20;
    return 0;
}
