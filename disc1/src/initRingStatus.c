/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 StRingAddr;

/**
 * Clears count slots of the CD streaming status ring starting at startIndex, zeroing the first word of
 * each 32-byte entry.
 */
void initRingStatus(s32 startIndex, u32 count) {
    u8 __repair_frame[8];
    s32 index;
    u32 i;

    i = 0;
    if (count != 0) {
        do {
            index = i + startIndex;
            i += 1;
            *(s32 *)(StRingAddr + (index << 5)) = 0;
        } while (i < count);
    }
}
