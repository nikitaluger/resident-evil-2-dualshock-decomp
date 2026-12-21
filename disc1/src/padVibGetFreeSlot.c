/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Returns a pointer to the first free pad vibration slot (first byte zero) in a 32-slot table with
 * 0xA-byte entries.
 */
u8 *padVibGetFreeSlot(u8 *slots) {
    u32 i;
    u8 *slot;

    slot = slots;
    i = 0;
loop_1:
    if (*slot != 0) {
        i += 1;
        slot += 0xA;
        if (i < 0x20U) {
            goto loop_1;
        }
    }
    return slot;
}
