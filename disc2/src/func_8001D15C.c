/* identical to func_8001D15C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gEspWorkArray[];

void func_8001D15C(s32 arg0, s8 arg1) {
    *(gEspWorkArray + ((arg0 & 0xFFFF) * 0x7C)) = arg1;
}
