/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Returns the 24-bit address from a primitive/OT tag word with the terminator bit (0x80000000) set.
 */
s32 getTerminatedAddr(s32 *tag) {
    return (*tag & 0xFFFFFF) | 0x80000000;
}
