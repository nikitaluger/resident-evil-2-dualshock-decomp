/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/* Zeroes count 32-bit words starting at dst, using a do-while loop. */ void clearWords(s32 *dst, s32 count) {
    char *p;
    s32 n;

    p = dst;
    n = count;
    do {
        *(s32 *)p = 0;
        n -= 1;
        p += 4;
    } while (n > 0);
}
