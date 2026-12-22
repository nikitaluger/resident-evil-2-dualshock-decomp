/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Clears a buffer by writing zero to count consecutive 32-bit words.
 */
void clearWordBuffer(s32 *dst, s32 count) {
    char *ptr;
    s32 remaining;

    ptr = dst;
    remaining = count;
    do {
        *(s32 *)ptr = 0;
        remaining -= 1;
        ptr += 4;
    } while (remaining > 0);
}
