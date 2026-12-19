/* identical to func_800923BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern volatile s32 *D_800B2790;
extern volatile s32 *D_800B2794;
extern volatile s32 *D_800B2798;
extern volatile s32 *D_800B279C;

void func_80092374(s32 arg0) {
    *D_800B2790 = 0x04000002;
    *D_800B2794 = arg0;
    *D_800B2798 = 0;
    *D_800B279C = 0x01000401;
}
