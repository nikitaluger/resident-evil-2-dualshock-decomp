/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/* Preserves the lower 24 bits of an ordering-table tag word and sets the 0x80000000 end/flag bit. */ s32 setOtTagEndFlag(s32 *tag) {
    return (*tag & 0xFFFFFF) | 0x80000000;
}
