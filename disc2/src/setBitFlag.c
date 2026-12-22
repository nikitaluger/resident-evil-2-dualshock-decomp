/* identical to func_8007730C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Sets the bit selected by bitIndex in a packed bitfield (word = bitIndex >> 5, bit = 0x80000000 >>
 * (bitIndex & 0x1F)).
 */
void setBitFlag(s32 bitfield, u32 bitIndex) {
    s32 *word;

    word = ((bitIndex >> 5) * 4) + bitfield;
    *word |= 0x80000000U >> (bitIndex & 0x1F);
}
