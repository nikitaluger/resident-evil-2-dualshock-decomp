/* identical to func_8009236C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *D_800B278C;
extern volatile s32 *D_800B2790;

s32 func_80092324(s32 *arg0, s32 arg1) {
    s32 i;
    *D_800B2790 = 0x04000000;
    for (i = arg1 - 1; i != -1; i--) {
        *D_800B278C = *arg0++;
    }
    return 0;
}
