/* identical to func_8008B014 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void cdResetIntr(void);
void func_80086100(s32, s32);
extern s32 D_800AD1F4;
extern s32 g_cdSyncCallback;
extern s32 g_cdReadyCallback;

void func_8008AFCC(void) {
    D_800AD1F4 = 0;
    cdResetIntr();
    g_cdSyncCallback = 0;
    g_cdReadyCallback = 0;
    func_80086100(0, 0);
}
