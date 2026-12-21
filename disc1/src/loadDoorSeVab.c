void SsVabClose(s16 vabId);
s16 SsVabOpenHeadSticky(s32 vhAddr, s16 bank, s32 size);
s16 SsVabTransBody(s32 vbAddr, s16 vabId);
s16 vabWaitTransferComplete(s16 immediate);
extern s8 Vab_id[];
extern s32 pVh_tbl;
extern s32 pEdt_adr;
extern s32 D_801FC330;

/* The copy loop moves the VAB image 16 bytes at a time; the 8-byte tail after
   the header holds a link-time offset that has to be relocated. */
typedef struct VabChunk { s32 w[4]; } VabChunk;
typedef struct VabTail { u8 b[8]; } VabTail;

/**
 * Reloads the door sound-effect VAB (bank 0) from the image at 0x80192A20 that
 * the door transition read from the CD into the buffer at 0x80190000: copies
 * the VAB header block into the sound work area at 0x801FB700, relocates the
 * VAB header pointer stored in its tail, closes any VAB already open, then
 * opens the new one (retrying while SsVabOpenHeadSticky fails), transfers the
 * VAB body and waits for the transfer to complete.
 */
void loadDoorSeVab(void) {
    s8 vabId;
    s8 *vabIdPtr;
    VabChunk *src;
    VabChunk *srcEnd;
    VabChunk *dst;

    dst = (VabChunk *)0x801FB700;  /* sound work area */
    src = (VabChunk *)0x80192A20;  /* VAB image in the CD read buffer */
    do {
        srcEnd = (VabChunk *)0x80193650;
    } while (0);
    do {
        *dst = *src;
        src++;
        dst++;
    } while (src != srcEnd);
    *(VabTail *)dst = *(VabTail *)src;
    vabIdPtr = Vab_id;
    pVh_tbl = D_801FC330 + 0x801FB700;
    if (*vabIdPtr >= 0) {
        SsVabClose(*vabIdPtr);
        *vabIdPtr = -1;
    }
    pEdt_adr = 0x801FB700;
    do {
        vabId = SsVabOpenHeadSticky(pVh_tbl, 0, 0x3DC50);
        Vab_id[0] = vabId;
    } while (vabId == -1);
    SsVabTransBody(0x80193658, Vab_id[0]);
    vabWaitTransferComplete(1);
}
