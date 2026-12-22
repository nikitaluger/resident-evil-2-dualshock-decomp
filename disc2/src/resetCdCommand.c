/* identical to func_8008BCBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gCdCommandQueue;
extern s32 g_cdState;
extern s32 g_cdResultCode;
void cdResetIntr(void);

/**
 * Resets the CD command queue and interrupt state, restoring a pending read state when the command
 * result requires it.
 */
void resetCdCommand(void) {
    gCdCommandQueue = 0;
    cdResetIntr();
    if (g_cdState == 2) {
        s32 resultCode;

        resultCode = g_cdResultCode;
        if (resultCode == 0xB) {
            g_cdState = 1;
            g_cdResultCode = resultCode;
        }
    }
}
