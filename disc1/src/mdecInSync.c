s32 mdecGetStatus(void);
s32 mdecWaitInSync(void);

/**
 * Syncs on the MDEC busy bit. With mode 0 it blocks until the bit clears via mdecWaitInSync; with any
 * other mode it immediately returns bit 29 of the MDEC status register.
 */
s32 mdecInSync(s32 mode) {
    if (mode != 0) {
        return ((u32)mdecGetStatus() >> 0x1D) & 1;
    }
    return mdecWaitInSync();
}
