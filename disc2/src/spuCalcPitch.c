static inline u32 _spu_2pitch(u32 base, u32 offset) {
    u32 pitch0 = base << 12;
    u32 factor = 0x103B;
    u32 pitch1 = base * factor;
    s32 steps = offset / 32;
    s32 frac = offset % 32;
    s32 i;

    for (i = 0; i < steps; i++) {
        pitch0 = base * factor;
        factor *= 0x103B;
        factor >>= 12;
        pitch1 = base * factor;
    }

    return (pitch0 + ((pitch1 - pitch0) >> 5) * frac) >> 12;
}

/** Converts a note and fine value into the SPU's 14-bit pitch word relative to a
 * center note: whole octaves shift the 0x1000 base pitch and the remaining
 * fraction is interpolated by _spu_2pitch, clamped to 0x3FFF. */
u16 spuCalcPitch(u16 centerNote, u16 centerFine, u16 note, u16 fine) {
    s32 noteDiff;
    s32 absDelta;
    s32 octave;
    s32 noteRem;
    u16 basePitch;
    u32 pitch;
    s32 centerPitch;
    s32 notePitch;

    centerPitch = (centerNote << 7) + centerFine;
    notePitch = (note << 7) + fine;
    noteDiff = notePitch - centerPitch;
    absDelta = noteDiff < 0 ? -noteDiff : noteDiff;

    octave = absDelta / 1536;
    noteRem = absDelta % 1536;

    if (noteDiff >= 0) {
        basePitch = 0x1000 << octave;
    } else {
        if (noteRem != 0) {
            octave += 1;
            noteRem = 0x600 - noteRem;
        }
        basePitch = 0x1000 >> octave;
    }

    pitch = _spu_2pitch(basePitch, noteRem < 0 ? -noteRem : noteRem);

    if (pitch >= 0x4000) {
        pitch = 0x3FFF;
    }

    return pitch;
}
