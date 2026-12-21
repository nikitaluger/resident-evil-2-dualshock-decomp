/* identical to func_80082F4C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 g_spuPitchTable[];
extern u8 g_svmCurNote;
extern u8 g_svmCurToneCenter;
extern u8 g_svmCurToneShift;

/**
 * Calculates the SPU pitch for the current SVM voice from its note, center note, and fine-shift values
 * using the SPU pitch table.
 */
s32 svmCalcKeyPitch(void) {
    u32 fineShift;
    s16 noteIndex;
    s16 octave;
    s16 semitone;
    s32 pitch;

    fineShift = g_svmCurToneShift;
    noteIndex = g_svmCurNote + 0x3C - g_svmCurToneCenter;
    if ((s32)fineShift < 0) {
        fineShift += 7;
    }
    fineShift >>= 3;
    semitone = noteIndex % 12;
    if (fineShift >= 0x10) {
        fineShift = 0xF;
    }
    pitch = (*(u16 *)(((semitone * 16 + (u16)fineShift) << 1) + (u8 *)g_spuPitchTable));
    octave = noteIndex / 12 - 5;
    if (octave > 0) {
        pitch <<= octave;
    } else if (octave < 0) {
        pitch = (pitch & 0xFFFF) >> -octave;
    }
    return pitch & 0xFFFF;
}
