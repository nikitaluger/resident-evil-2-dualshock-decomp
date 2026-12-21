/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/* Counts how many of the 32 pad-vibration slots (0xA bytes apart) are non-zero; returns the active count. */ s32 padVibCountActive(u8 *vibSlots) {
    s32 activeCount;
    u32 i;
    u8 *slot;

    slot = vibSlots;
    activeCount = 0;
    i = 0;
    do {
        if (*slot != 0) {
            activeCount += 1;
        }
        i += 1;
        slot += 0xA;
    } while (i < 0x20U);
    return activeCount;
}
