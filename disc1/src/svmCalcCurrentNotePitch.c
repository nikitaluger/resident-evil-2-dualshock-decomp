extern u16 gSvPitchTable[];
extern u8 gSvCurrentNote;
extern u8 gSvToneCenter;
extern u8 gSvToneShift;

/**
 * Computes the SPU pitch for the note currently held by the sound virtual machine: it offsets the
 * current note by the tone center, looks the semitone and fine-tune fraction up in gSvPitchTable, and
 * scales the result by octave. Returns the 16-bit pitch value.
 */
s32 svmCalcCurrentNotePitch(void) {
    u32 fineTune;
    s16 note;
    s16 octave;
    s16 semitone;
    s32 pitch;

    fineTune = gSvToneShift;
    note = gSvCurrentNote + 0x3C - gSvToneCenter;
    if ((s32)fineTune < 0) {
        fineTune += 7;
    }
    fineTune >>= 3;
    semitone = note % 12;
    if (fineTune >= 0x10) {
        fineTune = 0xF;
    }
    pitch = (*(u16 *)(((semitone * 16 + (u16)fineTune) << 1) + (u8 *)gSvPitchTable));
    octave = note / 12 - 5;
    if (octave > 0) {
        pitch <<= octave;
    } else if (octave < 0) {
        pitch = (pitch & 0xFFFF) >> -octave;
    }
    return pitch & 0xFFFF;
}
