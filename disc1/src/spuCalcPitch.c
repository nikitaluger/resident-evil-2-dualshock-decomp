static inline u32 _spu_2pitch(u32 center, u32 note) {
    u32 p0 = center << 12;
    u32 factor = 0x103B;
    u32 p1 = center * factor;
    s32 s = note / 32;
    s32 f = note % 32;
    s32 i;

    for (i = 0; i < s; i++) {
        p0 = center * factor;
        factor *= 0x103B;
        factor >>= 12;
        p1 = center * factor;
    }

    return (p0 + ((p1 - p0) >> 5) * f) >> 12;
}

/**
 * Converts a target note and fine value into an SPU pitch (12-bit fixed point, 0x1000 = unity)
 * relative to a centre note/fine: octave distance scales the base pitch, the remainder is interpolated
 * through _spu_2pitch, and the result is clamped to 0x3FFF.
 */
u16 spuCalcPitch(u16 center_note, u16 center_fine, u16 note, u16 fine) {
    s32 diff;
    s32 abs_diff;
    s32 octave;
    s32 note_rem;
    u16 base;
    u32 pitch;
    s32 center;
    s32 val;

    center = (center_note << 7) + center_fine;
    val = (note << 7) + fine;
    diff = val - center;
    abs_diff = diff < 0 ? -diff : diff;

    octave = abs_diff / 1536;
    note_rem = abs_diff % 1536;

    if (diff >= 0) {
        base = 0x1000 << octave;
    } else {
        if (note_rem != 0) {
            octave += 1;
            note_rem = 0x600 - note_rem;
        }
        base = 0x1000 >> octave;
    }

    pitch = _spu_2pitch(base, note_rem < 0 ? -note_rem : note_rem);

    if (pitch >= 0x4000) {
        pitch = 0x3FFF;
    }

    return pitch;
}
