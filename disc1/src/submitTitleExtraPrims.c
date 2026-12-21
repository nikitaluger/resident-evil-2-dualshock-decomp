extern s32 G_pOt1[];
extern s32 gTitlePrim[];
extern u8 gCbufId;
void addPrimToList(s32, s32);

/**
 * Submits the title SPRT2 cell at +0x600 and its draw-mode prim
 * into the title ordering table for the current buffer page.
 */
void submitTitleExtraPrims(void) {
    s32 *pOt1;
    s32 *pPrim;

    pOt1 = G_pOt1;
    pPrim = gTitlePrim;
    {
        s32 m = gCbufId * 0x14 + 0x600;
        addPrimToList(pOt1[0] + 4, pPrim[0] + m);
    }
    {
        s32 m = gCbufId * 0xC + 0x628;
        addPrimToList(pOt1[0] + 4, pPrim[0] + m);
    }
}
