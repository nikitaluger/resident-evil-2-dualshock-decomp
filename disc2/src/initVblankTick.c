/* identical to func_80086794 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gVblankCallbacks[];
extern s32 gTickCount;
extern s32 *gTimer1ModeReg;
extern void clearWordArray(s32 *arg0, s32 arg1);
extern void InterruptCallback(s32 arg0, void *arg1);
extern s32 installVblankCallback(s32 arg0, s32 arg1);
extern void vblankTickDispatch(void);

/**
 * Initializes the vblank tick system: programs the tick source, resets the tick counter, clears the
 * vblank callback table and registers vblankTickDispatch as the VBLANK interrupt handler. Returns the
 * tick-source helper pointer for the caller.
 */
void *initVblankTick(void) {
    *gTimer1ModeReg = 0x107;
    gTickCount = 0;
    clearWordArray(gVblankCallbacks, 8);
    InterruptCallback(0, vblankTickDispatch);
    return installVblankCallback;
}
