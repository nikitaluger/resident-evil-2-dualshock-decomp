/* identical to func_800867EC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 gTickCount;
extern void (*gVblankCallbacks[])(void);

/* Increments the vblank tick counter, then calls each non-null callback in the 8-entry gVblankCallbacks table. */ void vblankTickDispatch(void) {
    s32 i;

    gTickCount++;
    for (i = 0; i < 8; i++) {
        if (gVblankCallbacks[i] != 0) {
            gVblankCallbacks[i]();
        }
    }
}
