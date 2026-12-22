/* identical to func_80049644 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_polyEff[];
void initPolyGt4Packet(u8 *arg0);

/* Resets every polygon-effect slot: clears its active flag, re-initialises its two Gouraud-shaded POLY_GT4 packets and zeroes its colour words to mid grey. */ void initPolyEffects(void) {
    u32 slotIndex;
    u8 *polyEff;

    slotIndex = 0x20;
    polyEff = g_polyEff;
    do {
        polyEff[0x0A] = 0;
        polyEff[0x0B] = 0;
        polyEff[0x12] = 0;
        polyEff[0x13] = 0;
        *(u32 *)(polyEff + 0x14) = 0x808080;
        initPolyGt4Packet(polyEff + 0x18);
        initPolyGt4Packet(polyEff + 0x4C);
        slotIndex--;
    } while (slotIndex != 0);
}
