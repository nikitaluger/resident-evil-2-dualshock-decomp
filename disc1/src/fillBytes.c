/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Fills count bytes at dst with the given byte value.
 */
void fillBytes(s8 *dst, s8 value, s32 count) {
    u8 __repair_frame[8];
    s32 remaining;
    s8 *p;

    p = dst;
    remaining = count - 1;
    if (count != 0) {
        do {
            *p = value;
            remaining -= 1;
            p += 1;
        } while (remaining != -1);
    }
}
