/**
 * Returns the GTE leading-zero count for the given value. Used by math/rendering code to normalize
 * fixed-point values.
 */
s32 gteLeadingZeroCount(s32 value) {
    s32 leadingZeros;
    gte_Lzc_lib(leadingZeros, value);
    return leadingZeros;
}
