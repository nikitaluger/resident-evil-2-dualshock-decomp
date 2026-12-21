/* identical to cdRingReadyCallback in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s8 gCdStatus;
extern char gCdResult[];

void cdRingReadyCallback(s32 arg0, s32 arg1) {
    s32 i;

    i = 7;
    do {
        *(gCdResult + i) = *(u8 *) (arg1 + i);
    } while (i-- != 0);
    if ((arg0 & 0xFF) == 2) {
        gCdStatus = 1;
        return;
    }
    gCdStatus = 0;
}

