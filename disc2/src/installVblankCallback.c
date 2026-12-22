/* identical to func_80086864 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gVblankCallbacks[];

/**
 * Stores callback into one slot of the vblank callback table, skipping the store when the slot already
 * holds it. initVblankTick uses it to register the per-frame handlers.
 */
void installVblankCallback(s32 slot, s32 callback) {
    if (callback != gVblankCallbacks[slot]) {
        gVblankCallbacks[slot] = callback;
    }
}
