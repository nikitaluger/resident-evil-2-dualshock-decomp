/* identical to func_8008BCBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800AD1F4;
extern s32 g_cdState;
extern s32 g_cdResultCode;
void cdResetIntr(void);

void resetCdCommand(void) {
    D_800AD1F4 = 0;
    cdResetIntr();
    if (g_cdState == 2) {
        s32 mode;

        mode = g_cdResultCode;
        if (mode == 0xB) {
            g_cdState = 1;
            g_cdResultCode = mode;
        }
    }
}
