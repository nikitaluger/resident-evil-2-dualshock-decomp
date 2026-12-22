/* identical to func_800397B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Scans a table of 32 10-byte vibration slots and returns a pointer to the first free slot (first byte
 * zero).
 */
u8 *padVibAllocSlot(u8 *slots) {
    u32 index;
    u8 *slot;

    slot = slots;
    index = 0;
loop_1:
    if (*slot != 0) {
        index += 1;
        slot += 0xA;
        if (index < 0x20U) {
            goto loop_1;
        }
    }
    return slot;
}
