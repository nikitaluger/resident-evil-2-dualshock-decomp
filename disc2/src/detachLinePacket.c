/* identical to detachLinePacket in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800DFD24;
extern s32 *D_800DFD28;

void detachLinePacket(void) {
    *D_800DFD28 = (*D_800DFD28 & 0xFF000000) | (D_800DFD24 & 0xFFFFFF);
}
