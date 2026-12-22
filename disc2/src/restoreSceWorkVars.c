/* identical to func_8005A414 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u16 gSceWorkVar;

/**
 * Copies 0x11C bytes of SCE work-variable state from a source buffer into the global SCE work area.
 */
void restoreSceWorkVars(s32 src) {
    s32 count;
    char *srcPtr;
    char *dstPtr;

    count = 0x8E;
    dstPtr = &gSceWorkVar;
    srcPtr = src + 0x11C;
    do {
        dstPtr -= 2;
        srcPtr -= 2;
        count -= 1;
        *(u16 *)dstPtr = *(u16 *)srcPtr;
    } while (count != 0);
}
