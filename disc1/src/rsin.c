/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 sinLookup(s32);                             /* extern */

/**
 * Returns the fixed-point sine of an angle given in 12-bit units (0x1000 = a full turn), exploiting
 * sine's odd symmetry for negative angles.
 */
s32 rsin(s32 angle) {
    if (angle < 0) {
        return -sinLookup(-angle & 0xFFF);
    }
    return sinLookup(angle & 0xFFF);
}
