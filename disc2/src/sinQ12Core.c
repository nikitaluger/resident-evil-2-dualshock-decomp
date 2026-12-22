/* identical to func_8008CD00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 g_sinTableQ3Base[];
extern s16 gSinTable[];

/* Returns the sine of a 12-bit fixed-point angle (0x1000 = full turn): table lookup in quadrant 1, mirrored table for quadrants 2 and 4. */ s32 sinQ12Core(s32 arg0) {
    if (arg0 < 0x801) {
        if (arg0 < 0x401) {
            return gSinTable[arg0];
        }
        return gSinTable[0x800 - arg0];
    }
    if (arg0 < 0xC01) {
        return -g_sinTableQ3Base[arg0];
    }
    return -gSinTable[0x1000 - arg0];
}
