/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gCdAsyncSlots[];

/**
 * Sets the busy flag (bit 0x40) on a CD async slot's status word, marking that slot as in use.
 */
void setCdAsyncSlotFlag(s32 slot) {
    s32 offset;

    offset = slot << 7;
    *(u16 *) (gCdAsyncSlots + offset) = *(u16 *) (gCdAsyncSlots + offset) | 0x40;
}


