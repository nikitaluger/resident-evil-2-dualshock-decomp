void mdecLoadQuantTable(s32 *arg0, u32 arg1);

void func_800949DC(s32 *arg0, s32 arg1) {
    if (arg1 & 1) {
        *arg0 &= 0xF7FFFFFF;
    } else {
        *arg0 |= 0x08000000;
    }
    if (arg1 & 2) {
        *arg0 |= 0x02000000;
    } else {
        *arg0 &= 0xFDFFFFFF;
    }
    mdecLoadQuantTable(arg0, (u32)(u16)*arg0);
}
