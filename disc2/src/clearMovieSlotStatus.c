/* identical to func_80088D44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gMovieSlotStatus;

/**
 * Clears movie slot status entries by zeroing the status word for count slots starting at startSlot.
 * Each slot entry is 0x20 bytes in the movie slot status table.
 */
void clearMovieSlotStatus(s32 startSlot, u32 count) {
    u8 __repair_frame[8];
    s32 slotIndex;
    u32 i;

    i = 0;
    if (count != 0) {
        do {
            slotIndex = i + startSlot;
            i += 1;
            *(s32 *)(gMovieSlotStatus + (slotIndex << 5)) = 0;
        } while (i < count);
    }
}
