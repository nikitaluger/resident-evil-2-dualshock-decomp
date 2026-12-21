extern s32 G_pOt1[];
extern s32 gTitlePrim[];
extern u8 gCbufId;
void addPrimToList(s32, s32);
void submitTitleExtraPrims(void);

/**
 * Submits one title-screen SPRT2 cell for the current double-buffer page: links the cell's sprite and
 * draw mode at Ti.Prim+0x740/+0x768 into the title ordering table, then lets submitTitleExtraPrims submit the
 * cell at +0x600 the same way.
 */
void submitTitlePrims(void) {
    s32 *pOt1;
    s32 *pPrim;

    pOt1 = G_pOt1;
    pPrim = gTitlePrim;
    addPrimToList(pOt1[0] + 4, (s32)((char *)pPrim[0] + ((gCbufId * 0x14) + 0x740)));
    addPrimToList(pOt1[0] + 4, (s32)((char *)pPrim[0] + ((gCbufId * 0xC) + 0x768)));
    submitTitleExtraPrims();
}
