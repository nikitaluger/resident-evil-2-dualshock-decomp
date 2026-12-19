/* identical to func_80092330 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u32 *D_800B2790;
extern char D_800C3F14[];

void func_800922E8(u32 arg0) {
    *D_800B2790 = arg0;
    *(D_800C3F14 + (arg0 >> 0x18)) = (s8) arg0;
}
