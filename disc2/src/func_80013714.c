/* identical to func_80013714 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s8 D_800D52EF;
extern char D_800D52F0[];

void func_80013714(s32 arg0, s32 arg1) {
    s32 i;

    i = 7;
    do {
        *(D_800D52F0 + i) = *(u8 *) (arg1 + i);
    } while (i-- != 0);
    if ((arg0 & 0xFF) == 2) {
        D_800D52EF = 1;
        return;
    }
    D_800D52EF = 0;
}

