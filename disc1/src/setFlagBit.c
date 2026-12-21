/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Sets one bit in a bitfield array, using bitIndex>>5 to select the 32-bit word and
 * 0x80000000>>(bitIndex&0x1F) as the bit mask.
 */
void setFlagBit(s32 bitfield, u32 bitIndex) {
    s32 *wordPtr;

    wordPtr = ((bitIndex >> 5) * 4) + bitfield;
    *wordPtr |= 0x80000000U >> (bitIndex & 0x1F);
}
