extern u8 D_800A8904[];
extern void (*D_800A8998[])(u8 *arg0, u16 arg1);

void func_800628C4(u8 *arg0) {
    if ((*(u16 *)(arg0 + 0x21C) & 0x4000) == 0) {
        *(s16 *)(arg0 + 6) = 3;
        return;
    }
    if ((*(u16 *)(arg0 + 0x154) & 0xA000) == 0 || arg0[0x14E] == 0) {
        D_800A8998[D_800A8904[*(u8 *)(*(u8 **)(arg0 + 0x1B4) + 8)]](arg0, *(u16 *)(arg0 + 0x10E));
    }
}
