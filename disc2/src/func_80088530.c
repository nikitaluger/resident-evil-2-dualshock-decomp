/* identical to func_80088578 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 g_cdSyncCallback;
extern s32 g_cdReadyCallback;
extern s32 D_800ACDB8;
extern s32 D_800ACDBC;

void resetCallback(void);
void InterruptCallback();
void cdInterruptDispatch(void);

void func_80088530(void) {
    g_cdReadyCallback = 0;
    g_cdSyncCallback = 0;
    D_800ACDBC = 0;
    D_800ACDB8 = 0;
    resetCallback();
    InterruptCallback(2, cdInterruptDispatch);
}
