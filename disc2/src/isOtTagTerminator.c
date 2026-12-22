/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/* Returns nonzero when the ordering-table tag's lower 24-bit address is the 0xFFFFFF terminator. */ s32 isOtTagTerminator(s32 *tag) {
    return (*tag & 0xFFFFFF) == 0xFFFFFF;
}
