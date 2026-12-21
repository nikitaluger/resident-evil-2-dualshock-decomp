extern s32 StRingIdx3;
extern s32 StEndFrame;
extern s32 StRingAddr;
extern s32 StRingSize;

/**
 * Returns the next ready STR streaming ring sector. On a ready slot it marks the slot busy and outputs
 * the sector data and header pointers (0 on success, 1 when no sector is ready), wrapping past an
 * end-of-stream marker when needed.
 */
s32 StGetNext(s32 *addr, u16 **header) {
    volatile u16 *slot;

    slot = StRingAddr + (StRingIdx3 << 5);
    if (*slot == 1) {
        StRingIdx3 = 0;
        if (StEndFrame != 0) {
            *slot = 0;
        }
        slot = StRingAddr + (StRingIdx3 << 5);
    }
    if (*slot == 2) {
        *slot = 4;
        *addr = StRingAddr + (StRingSize << 5) + (StRingIdx3 * 0x7E0);
        *header = (u16 *)slot;
        return 0;
    }
    return 1;
}
