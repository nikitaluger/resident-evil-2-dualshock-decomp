extern u8 gPolyEff[];
void initGt4Prim(u8 *arg0);

/**
 * Resets the polygon-effect work area at gPolyEff: clears its state bytes, sets the shared RGB color
 * to 0x808080 and reinitializes the two embedded GT4 primitives, looping 32 times (the ROM keeps the
 * pointer on the first slot).
 */
void initPolyEff(void) {
    u32 count;
    u8 *pEff;

    count = 0x20;
    pEff = gPolyEff;
    do {
        pEff[0x0A] = 0;
        pEff[0x0B] = 0;
        pEff[0x12] = 0;
        pEff[0x13] = 0;
        *(u32 *)(pEff + 0x14) = 0x808080;
        initGt4Prim(pEff + 0x18);
        initGt4Prim(pEff + 0x4C);
        count--;
    } while (count != 0);
}
