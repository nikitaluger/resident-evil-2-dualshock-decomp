extern volatile u16 *spuRegs;

s32 func_800835E8(s32 arg0) {
    s32 v;

    if (arg0 < 0) {
        v = 0;
    } else {
        v = arg0;
        if (v >= 0x40) {
            v = 0x3F;
        }
    }
    spuRegs[0xD5] = (spuRegs[0xD5] & 0xC0FF) | ((v & 0x3F) << 8);
    return v;
}
