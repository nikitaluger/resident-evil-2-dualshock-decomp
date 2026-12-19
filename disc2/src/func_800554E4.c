/* identical to func_8005550C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_8009DB00[];
extern u8 D_800CC1A0[];
extern u8 *D_800CFD48;

s32 func_800554E4(u8 *arg0) {
    u8 *a3;
    u8 *a2;
    u8 *base;
    u8 *var_v0;
    u32 a0;
    u32 v1;
    s32 x;
    s32 y;
    s32 z;

    base = D_800CC1A0;
    a3 = *(u8 **)(arg0 + 0x1C);
    a2 = *(u8 **)(arg0 + 0x154);
    a0 = a3[2];
    v1 = a3[3];

    switch (a0 & 0xC0) {
    case 0x00:
        *(u8 **)(a2 + 0x80) = D_8009DB00;
        break;
    case 0x40:
        if (v1 & 0x80) {
            var_v0 = D_800CFD48 + (v1 & 0x7F) * 0xAC + 0x48;
        } else {
            var_v0 = base + 0x3A34;
        }
        *(u8 **)(a2 + 0x80) = var_v0;
        break;
    case 0x80:
        if (v1 & 0x80) {
            *(u8 **)(a2 + 0x80) = (u8 *)(*(s32 *)(*(s32 *)(base + a0 * 4 + 0x3A2C) + 0x198) + (v1 & 0x7F) * 0xAC + 0x48);
        } else {
            *(u8 **)(a2 + 0x80) = (u8 *)(*(s32 *)(base + a0 * 4 + 0x3A2C) + 0x24);
        }
        break;
    case 0xC0:
        *(u8 **)(a2 + 0x80) = (u8 *)(base + (a0 * 0x1F8 + 0xFFFEC73C)) + 0x54;
        break;
    }
    x = *(s16 *)(a3 + 4);
    y = *(s16 *)(a3 + 6);
    z = *(s16 *)(a3 + 8);
    *(s32 *)(a2 + 0x38) = x;
    *(s32 *)(a2 + 0x3C) = y;
    *(s32 *)(a2 + 0x40) = z;
    x = *(s16 *)(a3 + 0xA);
    y = *(s16 *)(a3 + 0xC);
    z = *(s16 *)(a3 + 0xE);
    *(s16 *)(a2 + 0x74) = x;
    *(s16 *)(a2 + 0x76) = y;
    *(s16 *)(a2 + 0x78) = z;
    *(u8 **)(arg0 + 0x1C) = a3 + 0x10;
    return 1;
}
