void rodemInitDrawPrims(void);
void addPrimToList(void *arg0, void *arg1);
extern u8 gCbufId[];
extern s32 *gRodemWorkBuf;

typedef struct {
    u8 pad[0x1a80];
    struct { u8 b[0x1c70]; } pktBuf[1];
} RodemWorkLayout;

/**
 * Flushes nPacket queued 16-byte Rodem terminal text packets from the work
 * buffer into the current packet buffer: every valid entry (flag byte 0xF)
 * becomes a five-word sprite primitive linked into its ordering-table bucket.
 * Finishes by re-initialising the terminal's draw-mode primitives.
 */
void flushRodemText(u32 nPacket) {
    s8 *pWork;
    u8 *pSrc;
    s32 *pDst;
    s8 *pSrcEnd;

    pWork = (s8 *)gRodemWorkBuf;
    pDst = &(((RodemWorkLayout *) pWork)->pktBuf[gCbufId[0]]);
    pSrc = pWork + 0x300;
    pSrcEnd = pSrc + nPacket * 0x10;

    do {
        if (pSrc[0xF] != 0) {
            pDst[0] = 0x04000000;
            pDst[1] = ((s32)pSrc[0xD] << 24) + 0x64000000 + (u8)pSrc[0xE] + ((s32)pSrc[0xE] << 8) + ((s32)pSrc[0xE] << 16);
            pDst[2] = *(s32 *)pSrc;
            pDst[4] = *(s32 *)(pSrc + 4);
            pDst[3] = *(s32 *)(pSrc + 8);
            addPrimToList((void *)((gCbufId[0] << 12) + (s32)(&gCbufId[0] - 0x23B4) + pSrc[0xC] * 4), pDst);
            pDst += 5;
        }
        pSrc += 0x10;
    } while (pSrc < pSrcEnd);

    rodemInitDrawPrims();
}
