/**
 * Converts a note offset to an SPU pitch multiplier in 12-bit fixed point (0x1000 = unity):
 * returns center * 2^(note/1536), interpolating linearly between the 1/48-octave steps whose
 * ratio is 0x103B (~4096 * 2^(1/48)).
 */
u32 spu2Pitch(s32 center, u32 note) {
    s32 pad[2];
    s32 p1;
    s32 step;
    s32 p0;
    u32 factor;
    u32 steps;

    factor = 0x103B;
    p0 = center << 12;
    step = 0;
    steps = note >> 5;
    note &= 0x1F;
    p1 = center * factor;
    if (steps != 0) {
        do {
            p0 = center * factor;
            factor *= 0x103B;
            factor >>= 12;
            p1 = center * factor;
            step += 1;
        } while (step < (s32)steps);
    }
    return (u32)(p0 + (((u32)(p1 - p0) >> 5) * note)) >> 12;
}
