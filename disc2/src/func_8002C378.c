/* identical to func_8002C378 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CC1A0[];
extern s32 D_800CFB2C;
extern s32 D_800CFB90;
extern s32 D_800DFBC8;
extern u8 D_800DFBD4[];
extern u8 D_800DFD0D[];
extern u8 D_8009DB68[];
extern u8 D_8009DB6E[];

void func_8008F8D0(void *arg0, void *arg1);

void func_8002C378(void) {
    u8 held_D_800DFD55;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 count;
    u8 *s0;
    u8 *p55;
    u8 *temp_v0;
    u16 temp_v0_2;
    u8 *cc;

    s0 = D_800DFBD4;
    cc = D_800CC1A0;
    count = 4;
    do {
        temp_v0_2 = *(u16 *)s0;
        temp_a0 = (s32)(temp_v0_2 << 16) >> 23;
        if ((s32)(temp_v0_2 << 16) >= 0) {
            *(u8 *)(s0 + ((*(u8 *)(cc + 0x23F8)) << 4) + 0x10) = (s0 + 8)[-3] & temp_a0;
            *(u8 *)(s0 + ((*(u8 *)(cc + 0x23F8)) << 4) + 0x11) = (s0 + 8)[-2] & temp_a0;
            *(u8 *)(s0 + ((*(u8 *)(cc + 0x23F8)) << 4) + 0x12) = (s0 + 8)[-1] & temp_a0;
            *(u16 *)s0 += *(u16 *)((s0 + 8) - 6);
            *(s32 *)((((*(u8 *)(cc + 0x23F8)) << 4) + (s32)s0) + 0x14) = *(s32 *)((s0 + 8) + 0x3C);
            *(s32 *)((((*(u8 *)(cc + 0x23F8)) << 4) + (s32)s0) + 0x18) = *(s32 *)((s0 + 8) + 0x40);
            if (count < 2) {
                func_8008F8D0((u8 *)*(s32 *)(cc + 0x20C8) + ((s0 + 8)[0] * 4), &s0[((*(u8 *)(cc + 0x23F8)) << 4) + 0xC]);
                func_8008F8D0((u8 *)*(s32 *)(cc + 0x20C8) + ((s0 + 8)[0] * 4), &s0[((*(u8 *)(cc + 0x23F8)) * 0xC) + 0x2C]);
            } else {
                func_8008F8D0((u8 *)*(s32 *)(cc + 0x40) + ((s0 + 8)[0] * 4), &s0[((*(u8 *)(cc + 0x23F8)) << 4) + 0xC]);
                func_8008F8D0((u8 *)*(s32 *)(cc + 0x40) + ((s0 + 8)[0] * 4), &s0[((*(u8 *)(cc + 0x23F8)) * 0xC) + 0x2C]);
            }
        }
        s0 += 0x4C;
        count--;
    } while (count > 0);

    if (D_800CFB90 & 0x10) {
        if (D_800DFD0D[0] < 0xF0) {
            D_800DFD0D[0] += 0x10;
        }
    } else if (D_800DFD0D[0] >= 0x10) {
        D_800DFD0D[0] -= 0x10;
    }

    s0 = D_8009DB68;
    p55 = D_800DFD0D;
    temp_a0_2 = *(u8 *)(cc + 0x23F8);
    temp_a0_2 <<= 4;
    held_D_800DFD55 = *p55;
    *(u8 *)(s0 + temp_a0_2 + 0x24) = held_D_800DFD55;
    *(u8 *)(s0 + temp_a0_2 + 0x25) = held_D_800DFD55;
    *(u8 *)(s0 + temp_a0_2 + 0x26) = held_D_800DFD55;
    *(u8 *)(s0 + temp_a0_2 + 4) = held_D_800DFD55;
    *(u8 *)(s0 + temp_a0_2 + 5) = held_D_800DFD55;
    D_8009DB6E[temp_a0_2] = held_D_800DFD55;

    if (!(D_800CFB2C & 0x4000) && (*p55 != 0)) {
        func_8008F8D0((u8 *)*(s32 *)(cc + 0x40) + 0x10, s0 + ((*(u8 *)(cc + 0x23F8)) << 4));
        temp_v0 = s0 + 0x20;
        func_8008F8D0((u8 *)*(s32 *)(cc + 0x40) + 0x10, temp_v0 + ((*(u8 *)(cc + 0x23F8)) << 4));
        func_8008F8D0((u8 *)*(s32 *)(cc + 0x40) + 0x10, (u8 *)D_800DFBC8 + 0x70);
    }
}
