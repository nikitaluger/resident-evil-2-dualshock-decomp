/* identical to func_80082F4C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800AB9FC[];
extern u8 D_800DCBEA;
extern u8 D_800DCBF8;
extern u8 D_800DCBF9;

s32 func_80082F04(void) {
    u32 fine;
    s16 note;
    s16 oct;
    s16 r;
    s32 pitch;

    fine = D_800DCBF9;
    note = D_800DCBEA + 0x3C - D_800DCBF8;
    if ((s32)fine < 0) {
        fine += 7;
    }
    fine >>= 3;
    r = note % 12;
    if (fine >= 0x10) {
        fine = 0xF;
    }
    pitch = (*(u16 *)(((r * 16 + (u16)fine) << 1) + (u8 *)D_800AB9FC));
    oct = note / 12 - 5;
    if (oct > 0) {
        pitch <<= oct;
    } else if (oct < 0) {
        pitch = (pitch & 0xFFFF) >> -oct;
    }
    return pitch & 0xFFFF;
}
