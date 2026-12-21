/* identical to func_800883A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 *gCdStatusReg;
extern s8 *gCdParamReg;
extern u8 *gCdReg3;
extern volatile s32 *gComDelay;
extern volatile s8 gCdIntrStatus[];
extern volatile u8 g_cdStatBlock;
extern u8 g_cdStatCode;

/**
 * Resets the CD interrupt state: acknowledges any pending CD interrupt, clears the latched status
 * bytes and re-arms the CD delay counter.
 */
void cdResetIntr(void) {
    *gCdStatusReg = 1;
    if (*gCdReg3 & 7) {
        do {
            *gCdStatusReg = 1;
            *gCdReg3 = 7;
            *gCdParamReg = 7;
        } while (*gCdReg3 & 7);
    }
    *(volatile u8 *)&g_cdStatCode = 0;
    g_cdStatBlock = *(volatile u8 *)&g_cdStatCode;
    gCdIntrStatus[0] = 2;
    *gCdStatusReg = 0;
    *gCdReg3 = 0;
    *gComDelay = 0x1325;
}
