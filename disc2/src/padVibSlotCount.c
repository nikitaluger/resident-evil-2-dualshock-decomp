/* identical to func_800397E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Counts how many of the 32 vibration slots (0xA bytes each) in the pad vibration table are in use,
 * i.e. have a non-zero first byte.
 */
s32 padVibSlotCount(u8 *slots) {
    s32 count;
    u32 i;
    u8 *slot;

    slot = slots;
    count = 0;
    i = 0;
    do {
        if (*slot != 0) {
            count += 1;
        }
        i += 1;
        slot += 0xA;
    } while (i < 0x20U);
    return count;
}
