/* adapted from similar verified C in setCdAsyncSlotFlag in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gCdAsyncSlots[];

/**
 * Clears the busy flag (bit 0x40) on a CD async slot's status word, marking that slot as no longer in
 * use.
 */
void clearCdAsyncSlotFlag(s32 slot) {
    s32 offset;

    offset = slot << 7;
    *(u16 *) (gCdAsyncSlots + offset) = *(u16 *) (gCdAsyncSlots + offset) & 0xFFBF;
}




