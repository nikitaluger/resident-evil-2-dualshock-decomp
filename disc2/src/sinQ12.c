/* identical to func_8008CCC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 sinQ12Core(s32);                             /* extern */

/* Returns the sine of a 12-bit fixed-point angle (0x1000 = full turn); negative angles are mirrored through the origin before the quadrant lookup. */ s32 sinQ12(s32 angle) {
    if (angle < 0) {
        return -sinQ12Core(-angle & 0xFFF);
    }
    return sinQ12Core(angle & 0xFFF);
}
