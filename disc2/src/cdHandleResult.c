/* identical to func_8008B8D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 g_cdState;
extern s32 g_cdResultCode[];
extern s32 g_cdParamA;
extern s32 gCdTimeout;
extern s32 gCdSuccessCount;

/* CD state machine: transitions CD result-code state based on status flags and result values. */ void cdHandleResult(s32 status, u8 *pStat) {
    s32 modeC = 0xC;
    s32 once;
    s32 *pResult = g_cdResultCode;

    if (pResult[0] == modeC) {
        pResult[0] = 0xD;
    }
join_0:
    if ((status & 0xFF) == 2) {
        if (pResult[0] == 0xD) {
            if (!(*pStat & 0x10)) {
                g_cdState = 2;
                pResult[0] = 0xE;
                g_cdParamA = 0x15;
                gCdSuccessCount += 1;
            }
        } else if (pResult[0] == 0xE) {
            if (pResult[1] == 0x15) {
                if (!(*pStat & 0x10)) {
                    g_cdState = 2;
                    pResult[0] = 0xE;
                    pResult[1] = 0x16;
                    gCdTimeout = 0;
                }
            } else if (pResult[1] == 0x16) {
                if (*pStat & 2) {
                    g_cdState = 2;
                    pResult[0] = 0xE;
                    pResult[1] = 0x17;
                } else if (gCdTimeout >= 0x12D) {
                    g_cdState = 3;
                }
            } else if (pResult[1] == 0x17) {
                g_cdState = 2;
                pResult[0] = 0xE;
                pResult[1] = 0x18;
            } else if (pResult[1] == 0x18) {
                if (*pStat == 2) {
                    g_cdState = 1;
                    pResult[0] = 0xB;
                }
            }
        }
    } else if (*pStat & 0x10) {
        g_cdState = 2;
        pResult[0] = modeC;
    }
    do { once = 0; } while (0); if (once) goto join_0;
}
