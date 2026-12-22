/* identical to func_80077360 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Tests whether bitIndex is set in a bitfield stored as 32-bit words and returns the masked bit value.
 */
s32 checkBitFlag(s32 bitfield, u32 bitIndex) {
    return *(s32 *)(((bitIndex >> 5) * 4) + bitfield) & (0x80000000U >> (bitIndex & 0x1F));
}
