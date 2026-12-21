extern u8 gCbufId[];
extern s32 *gRodemWorkBuf;

void initDrawModePrim(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void addPrimToList(void *arg0, void *arg1);

/**
 * Initializes eight Rodem terminal draw-mode primitives for the current GPU buffer and links each into
 * its ordering-table slot. Called after flushing terminal text packets to reset the draw-mode chain.
 */
void rodemInitDrawPrims(void) {
    s32 workBase;
    s32 remaining;
    u8 *bufIdPtr;
    u8 *otEntry;
    s32 primOffset;
    s32 primBase;
    s32 primBase2;

    workBase = (s32) gRodemWorkBuf;
    remaining = 8;
    bufIdPtr = gCbufId;
    otEntry = bufIdPtr - 0x2394;
    primOffset = 0x60;
    do {
        otEntry -= 4;
        primOffset -= 0xC;
        primBase = (*bufIdPtr * 0x60) + 0x19C0;
        initDrawModePrim((void *) (workBase + primBase + primOffset), 0, 0, 0x85, 0);
        remaining--;
        primBase2 = (*bufIdPtr * 0x60) + 0x19C0;
        addPrimToList((void *) ((*bufIdPtr << 12) + (s32) otEntry), (void *) (workBase + primBase2 + primOffset));
    } while (remaining != 0);
}
