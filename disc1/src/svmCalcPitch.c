extern s32 *gSvVagAtr;
extern u8 gSvToneBank;
extern u8 gSvCurTone;
extern u16 gSvPitchTable[];

/**
 * Computes a voice pitch from a note number and fine-tune: reads the current tone's VAG attributes,
 * splits the sample pitch into a 16-step table index and an octave carry, then looks the note up in
 * the pitch table and shifts the result by the octave distance from note 60. Used when keying on a
 * voice.
 */
s32 svmCalcPitch(s32 note, s32 fineTune) {
    int noteBase;
    s16 octaveShift;
    s32 pitchDiv8;
    s32 noteOffset;
    s32 octaveCarry;
    s16 tableIndex;
    s32 pitchSum;
    u16 pitch;
    u8 *vagAtr;

    vagAtr = (u8 *)(((gSvCurTone + (gSvToneBank * 0x10)) << 5) + (s32)gSvVagAtr);
    pitchSum = (fineTune & 0xFFFF) + vagAtr[5];
    if (pitchSum < 0) {
        pitchSum += 7;
    }
    pitchDiv8 = pitchSum >> 3;
    tableIndex = pitchDiv8;
    octaveCarry = 0;
    if (pitchDiv8 >= 0x10) {
        octaveCarry = 1;
        tableIndex = pitchDiv8 - 0x10;
    }
    noteOffset = (noteBase = note + 0x3C) - vagAtr[4];
    octaveShift = ((s16)(octaveCarry + noteOffset) / 12) - 5;
    pitch = gSvPitchTable[((((s16)(octaveCarry + noteOffset) % 12) << 0x10) >> 0xC) + tableIndex];
    if (octaveShift > 0) {
        pitch <<= octaveShift;
    } else if (octaveShift < 0) {
        pitch = (u16)((s32)(pitch & 0xFFFF) >> -octaveShift);
    }
    return pitch & 0xFFFF;
}
