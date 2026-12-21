/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/* Clears bit number `bit` in the s32 flag array `flags`: computes the word offset (bit >> 5) * 4 and clears bit (0x80000000 >> (bit & 31)) via AND-NOT. */ void clearFlagBit(s32 flags, u32 bit) {
    s32 *word;

    word = ((bit >> 5) * 4) + flags;
    *word &= ~(0x80000000U >> (bit & 0x1F));
}
