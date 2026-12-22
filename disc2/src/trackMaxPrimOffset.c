/* identical to func_80077874 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern u8 gPrimBufferSlot[];
extern u8 gDrawBufferId;
extern u32 gMaxPrimOffset;
void sortPrimitives(void);

/* Sorts primitives, then measures how many 40-byte primitive entries into the current draw buffer the prim pointer has advanced, keeping the peak offset used. */ void trackMaxPrimOffset(void) {
    struct SVECTOR unusedVec;
    register u32 primPtr;
    register u32 bufBase;
    register u32 primEntrySize;

    (void)unusedVec;
    sortPrimitives();
    primPtr = *(u32 *)gPrimBufferSlot;
    bufBase = (u32)((u8 *)gPrimBufferSlot - 0x7800) + (u32)gDrawBufferId * 0x3C00;
    primEntrySize = 40;
    primPtr = (primPtr - bufBase) / primEntrySize;
    if (gMaxPrimOffset < primPtr) {
        gMaxPrimOffset = primPtr;
    }
}
