/* identical to func_80047030 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008D148(s32 arg0);

s16 func_80047008(s32 Vx, s32 Vz) {
    s32 Kakudo;

    Kakudo = 0x400;
    if (0 < Vz) {
        Kakudo = 0xC00;
    }
    if (Vx != 0) {
        Kakudo = func_8008D148((Vz << 0xC) / Vx);
        return (((Vx < 0) ? 0x800 : 0x1000) - Kakudo) & 0xFFF;
    }
    return Kakudo;
}
