/* identical to requiresMoreThanOneFreeSlot in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Returns nonzero for item IDs 0x0E-0x12, which require more than one free inventory slot when being
 * picked up.
 */
s32 requiresMoreThanOneFreeSlot(s32 itemId) {
    if (itemId != 0x13) {
        return (u32) (itemId - 0xE) < 6U;
    }
    return 0;
}
