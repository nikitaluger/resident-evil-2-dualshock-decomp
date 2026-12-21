/* identical to func_800835E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile u16 *gSpuRegisters;

s32 func_800835A0(s32 arg0) {
    s32 v;

    if (arg0 < 0) {
        v = 0;
    } else {
        v = arg0;
        if (v >= 0x40) {
            v = 0x3F;
        }
    }
    gSpuRegisters[0xD5] = (gSpuRegisters[0xD5] & 0xC0FF) | ((v & 0x3F) << 8);
    return v;
}
