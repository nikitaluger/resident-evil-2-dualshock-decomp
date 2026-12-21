typedef union {
    u16 word;
    struct { u8 lo; u8 hi; } byte;
} RandWork;

extern u32 gRndSeed[];

/* Advances the 16-bit pseudo-random seed in gRndSeed[0] and returns its new low byte. */
u8 Rnd(void) {
    RandWork work;
    u16 mix;

    work.word = gRndSeed[0];
    work.byte.lo += (mix = (gRndSeed[0] >> 7) & 0xFF);
    work.byte.hi = mix;
    gRndSeed[0] = work.word;
    return work.byte.lo;
}
