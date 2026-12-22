/* identical to func_80085DF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSpuTransferBusy;
extern s32 gSpuDmaChannel;
extern s32 g_spuTransferMode;
s32 TestEvent(s32 arg0);

/**
 * Checks or waits for VAB transfer completion.
 *
 * Returns immediately when transfer is already marked complete/failed. Otherwise tests
 * the transfer event; when immediate mode is requested it waits until the event completes.
 */
s32 ssVabTransCompletedBody(s32 immediate) {
    s32 complete;
    s32 result;

    complete = 1;
    if ((g_spuTransferMode == complete) || (gSpuTransferBusy == complete)) {
        return 1;
    }
    result = TestEvent(gSpuDmaChannel);
    if (immediate == complete) {
        while (result == 0) {
            result = TestEvent(gSpuDmaChannel);
        }
        result = 1;
        goto block_8;
    }
    if (result == complete) {
block_8:
        gSpuTransferBusy = result;
    }
    return result;
}
