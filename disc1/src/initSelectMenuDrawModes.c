/* adapted from similar verified C in rodemInitDrawPrims (matched), with its names changed by decompdecomp */
extern u8 gCbufId[];
extern s32 *gSelectMenuWork;

void initDrawModePrim(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void addPrimToList(void *arg0, void *arg1);

/**
 * Builds the eight draw-mode primitives for the current select-menu double buffer and links each one
 * into the ordering table.
 */
void initSelectMenuDrawModes(void) {
    s32 workBase;
    s32 remaining;
    u8 *pCbufId;
    u8 *pOtList;
    s32 primOffset;
    s32 packetOfs;
    s32 packetOfs2;

    workBase = (s32) gSelectMenuWork;
    remaining = 8;
    pCbufId = gCbufId;
    pOtList = pCbufId - 0x2394;
    primOffset = 0x60;
    do {
        pOtList -= 4;
        primOffset -= 0xC;
        packetOfs = (*pCbufId * 0x60) + 0x9F8;
        initDrawModePrim((void *) (workBase + packetOfs + primOffset), 0, 0, 0x9A, 0);
        remaining--;
        packetOfs2 = (*pCbufId * 0x60) + 0x9F8;
        addPrimToList((void *) ((*pCbufId << 12) + (s32) pOtList), (void *) (workBase + packetOfs2 + primOffset));
    } while (remaining != 0);
}
