/* adapted from similar verified C in mdecInSync in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
s32 mdecGetStatus(void);
s32 mdecWaitOutSync(void);

/**
 * Syncs on the MDEC output DMA bit. With mode 0 it blocks until the output transfer finishes via
 * mdecWaitOutSync; with any other mode it immediately returns bit 24 of the MDEC status register.
 */
s32 mdecOutSync(s32 mode) {
    if (mode != 0) {
        return ((u32)mdecGetStatus() >> 24) & 1;
    }
    return mdecWaitOutSync();
}
