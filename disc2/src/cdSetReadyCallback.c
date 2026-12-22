/* dsCmdCallback sits at 0x800DCC60, 0xA8 bytes past the gDoorOrbitDist symbol.
 * Reaching it as a struct member makes gcc materialise the address once and
 * reuse it for both the load and the store. */
typedef struct {
    u8 pad[0xA8];
    s32 dsCmdCallback;
} DsCmdOverlay;

extern DsCmdOverlay gDoorOrbitDist;

/**
 * Installs a new CD command-completion callback (dsCmdCallback, run by dsCmdExec after each
 * command event) and returns the previous one. Passing 0 disables the callback.
 */
s32 cdSetReadyCallback(s32 callback) {
    s32 old = gDoorOrbitDist.dsCmdCallback;
    gDoorOrbitDist.dsCmdCallback = callback;
    return old;
}
