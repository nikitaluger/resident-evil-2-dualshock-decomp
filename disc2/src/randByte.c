typedef union {
    u16 word;
    struct { u8 low; u8 high; } bytes;
} RandWork;

extern u32 gRandSeed[];

/**
 * Advances the RNG state and returns the next pseudo-random byte.
 */
u8 randByte(void) {
    RandWork work;
    u16 carry;

    work.word = gRandSeed[0];
    work.bytes.low += (carry = (gRandSeed[0] >> 7) & 0xFF);
    work.bytes.high = carry;
    gRandSeed[0] = work.word;
    return work.bytes.low;
}
