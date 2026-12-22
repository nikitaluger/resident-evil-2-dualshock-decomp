/* identical to func_80077334 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Clears bit bitIndex in the 32-bit-word bit array at bits. Bit 0 is the most significant bit of the
 * first word (mask 0x80000000 >> (index & 31)), the convention used by the game's flag words.
 */
void clearBitFlag(s32 bits, u32 bitIndex) {
    s32 *word;

    word = ((bitIndex >> 5) * 4) + bits;
    *word &= ~(0x80000000U >> (bitIndex & 0x1F));
}
