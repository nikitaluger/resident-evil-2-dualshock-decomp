/* identical to cdRingReadyCallback in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s8 gCdStatus;
extern char gCdResult[];

/**
 * CD-drive ready callback. It copies the 8-byte result block into gCdResult, then sets gCdStatus to 1
 * when the low byte of the status code is 2 (a completed read) or 0 otherwise.
 */
void cdRingReadyCallback(s32 status, s32 resultBuf) {
    s32 i;

    i = 7;
    do {
        *(gCdResult + i) = *(u8 *) (resultBuf + i);
    } while (i-- != 0);
    if ((status & 0xFF) == 2) {
        gCdStatus = 1;
        return;
    }
    gCdStatus = 0;
}

