/* identical to func_80083010 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *g_svmTn;
extern u8 g_svmToneBase;
extern u8 g_svmTone;
extern u16 g_spuPitchTable[];

/* Computes an SVM sound-voice pitch value: reads tone data from the SVM table, combines note and base tone, indexes the pitch table, then applies an octave shift. Part of the sound voice manager. */ s32 svmCalcPitch(s32 note, s32 tone) {
    int sum0x3C;
    s16 octaveShift;
    s32 octave;
    s32 pitchIdx;
    s32 octaveCarry;
    s16 octaveRemain;
    s32 toneIdx;
    u16 pitch;
    u8 *toneData;

    toneData = (u8 *)(((g_svmTone + (g_svmToneBase * 0x10)) << 5) + (s32)g_svmTn);
    toneIdx = (tone & 0xFFFF) + toneData[5];
    if (toneIdx < 0) {
        toneIdx += 7;
    }
    octave = toneIdx >> 3;
    octaveRemain = octave;
    octaveCarry = 0;
    if (octave >= 0x10) {
        octaveCarry = 1;
        octaveRemain = octave - 0x10;
    }
    pitchIdx = (sum0x3C = note + 0x3C) - toneData[4];
    octaveShift = ((s16)(octaveCarry + pitchIdx) / 12) - 5;
    pitch = g_spuPitchTable[((((s16)(octaveCarry + pitchIdx) % 12) << 0x10) >> 0xC) + octaveRemain];
    if (octaveShift > 0) {
        pitch <<= octaveShift;
    } else if (octaveShift < 0) {
        pitch = (u16)((s32)(pitch & 0xFFFF) >> -octaveShift);
    }
    return pitch & 0xFFFF;
}
