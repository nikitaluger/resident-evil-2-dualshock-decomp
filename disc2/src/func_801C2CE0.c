/* identical to func_801C2CDC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_800313C0(s32 arg0, s32 arg1, void *arg2, s32 arg3);
extern s32 D_801C3E20;
extern u16 D_801C42E8;
extern u16 D_801C42EA;
extern u8 *D_801C4320;

void func_801C2CE0(void) {
    u8 *p;
    s8 temp;

    p = D_801C4320;
    temp = p[0x11D6] + p[0x11D7];
    p[0x11D6] = temp;
    if ((temp == 0xF) || (temp == 0)) {
        ((s8 *)p)[0x11D7] *= -1;
    }
    if (p[0x11D4] != 0) {
        func_800313C0(0x16, ((s32)(p[0x11D6] << 0x18) >> 0x1B) + 0x24, (void *)((s32)&D_801C3E20 + D_801C42EA), 0x44002);
    } else {
        func_800313C0(0x16, ((s32)(p[0x11D6] << 0x18) >> 0x1B) + 0x24, (void *)((s32)&D_801C3E20 + D_801C42E8), 0x44002);
    }
}
