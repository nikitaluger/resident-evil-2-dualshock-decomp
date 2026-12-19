/* identical to func_80092E6C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *D_800B2790;
extern volatile s32 *D_800B278C;

s32 func_80092E24(s32 arg0) {
    s32 v;

    *D_800B2790 = 0x10000007;
    if ((*D_800B278C & 0xFFFFFF) != 2) {
        *D_800B278C = (*D_800B2790 & 0x3FFF) | 0xE1001000;
        v = *D_800B278C;
        v = *D_800B2790;
        if (!(v & 0x1000)) {
            return 0;
        }
        if (!(arg0 & 8)) {
            return 1;
        }
        *D_800B2790 = 0x20000504;
        return 2;
    }
    if (!(arg0 & 8)) {
        return 3;
    }
    *D_800B2790 = 0x09000001;
    return 4;
}
