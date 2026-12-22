/* identical to func_80097694 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s32 (*gSioTransferSetupFn)();
extern s32 gSioTransferSetupActive;
s32 sioTransferByte(s32 port, s32 value);

/**
 * Runs the SIO transfer setup callback for the port, stores its result as the active setup state, and sends the initial transfer byte.
 */
void sioTransferStartSetup(s32 port) {
    gSioTransferSetupActive = gSioTransferSetupFn(port);
    sioTransferByte(port, -2);
}
