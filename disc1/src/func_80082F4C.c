extern u16 gSvPitchTable[];
extern u8 D_800DCC32;
extern u8 D_800DCC40;
extern u8 D_800DCC41;

s32 func_80082F4C(void) {
    u32 fine;
    s16 note;
    s16 oct;
    s16 r;
    s32 pitch;

    fine = D_800DCC41;
    note = D_800DCC32 + 0x3C - D_800DCC40;
    if ((s32)fine < 0) {
        fine += 7;
    }
    fine >>= 3;
    r = note % 12;
    if (fine >= 0x10) {
        fine = 0xF;
    }
    pitch = (*(u16 *)(((r * 16 + (u16)fine) << 1) + (u8 *)gSvPitchTable));
    oct = note / 12 - 5;
    if (oct > 0) {
        pitch <<= oct;
    } else if (oct < 0) {
        pitch = (pitch & 0xFFFF) >> -oct;
    }
    return pitch & 0xFFFF;
}
