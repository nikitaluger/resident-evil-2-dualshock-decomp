extern s32 gVsyncCallbackTable[];

/**
 * Installs a VBlank callback in the given slot if it differs from the current entry.
 */
void setVsyncCallback(s32 slot, s32 callback) {
    if (callback != gVsyncCallbackTable[slot]) {
        gVsyncCallbackTable[slot] = callback;
    }
}
