/* identical to func_8009624C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gPadSioCallbacks[];
extern void sioPollReadCallback(void);
extern void padSioCallback(void);

/**
 * Installs the pad SIO callbacks: stores padSioCallback as the pad handler and sioPollReadCallback as
 * the SIO read poll, clearing the block's state word and spare slot. Called by padInitDirect once the
 * pad ports are set up.
 */
void padInitDone(void) {
    do { s32 *t = gPadSioCallbacks; t[0] = (s32)padSioCallback; } while (0);
    gPadSioCallbacks[1] = (s32)sioPollReadCallback;
    gPadSioCallbacks[-1] = 0;
    gPadSioCallbacks[2] = 0;
}
