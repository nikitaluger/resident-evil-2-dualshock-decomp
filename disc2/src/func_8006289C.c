/* identical to func_800628C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800A88C0[];
extern void (*D_800A8954[])(u8 *arg0, u16 arg1);

void func_8006289C(u8 *arg0) {
    if ((*(u16 *)(arg0 + 0x21C) & 0x4000) == 0) {
        *(s16 *)(arg0 + 6) = 3;
        return;
    }
    if ((*(u16 *)(arg0 + 0x154) & 0xA000) == 0 || arg0[0x14E] == 0) {
        D_800A8954[D_800A88C0[*(u8 *)(*(u8 **)(arg0 + 0x1B4) + 8)]](arg0, *(u16 *)(arg0 + 0x10E));
    }
}
