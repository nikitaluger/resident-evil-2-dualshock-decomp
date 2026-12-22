/* identical to func_80079728 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 g_spuDmaDirect;
extern s32 g_spuTransferMode;

/**
 * Sets the SPU transfer mode and updates the normalized DMA-direct flag used by SPU transfers.
 */
void spuSetTransferMode(s32 mode) {
    s32 dmaDirect;

    switch (mode) {
    case 0:
        dmaDirect = 0;
        break;
    case 1:
        dmaDirect = 1;
        break;
    default:
        dmaDirect = 0;
        break;
    }
    g_spuTransferMode = mode;
    g_spuDmaDirect = dmaDirect;
}
