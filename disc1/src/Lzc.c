/**
 * Returns the number of leading zero bits in the given value using the GTE LZC instruction.
 */
s32 Lzc(s32 value) {
    s32 leadingZeros;
    gte_Lzc_lib(leadingZeros, value);
    return leadingZeros;
}
