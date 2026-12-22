/* identical to func_8009236C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *gpuDataPort;
extern volatile s32 *gpuControlPort;

/**
 * Selects CPU-to-GPU transfer direction on the GPU control port, then streams count words from words
 * into the GPU data port. Returns 0.
 */
s32 gpuSendWords(s32 *words, s32 count) {
    s32 remaining;
    *gpuControlPort = 0x04000000;
    for (remaining = count - 1; remaining != -1; remaining--) {
        *gpuDataPort = *words++;
    }
    return 0;
}
