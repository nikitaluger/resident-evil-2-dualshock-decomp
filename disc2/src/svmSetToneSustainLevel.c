/* identical to func_8007B9F0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad[0xA];
    u8 fA;
    u8 pad1[0x10 - 0xB];
    s16 f10;
    s16 f12;
    u8 pad2[0x24 - 0x14];
    u8 f24;
    u8 pad3[3];
} S784;

typedef struct {
    u8 pad[4];
    s16 f4;
    u8 pad1[0x12 - 6];
} S2;

void svmGetToneAtr(s16 a0, s16 a1, s16 a2, S784 *s);
void svmUnpackAdsr(u16 a0, u16 a1, S2 *out);
void svmPackAdsr(S2 *in, s16 *o1, s16 *o2);
void svmSetToneAtr(s16 a0, s16 a1, s16 a2, S784 *s);

/**
 * Loads a tone's ADSR, replaces the sustain-level field with the value from the supplied attribute,
 * then writes the updated ADSR back to the tone.
 */
void svmSetToneSustainLevel(s16 prog, s16 tone, s16 toneOfs, S784 s) {
    S2 adsr;
    s32 sustainLevel;

    sustainLevel = s.f24;
    svmGetToneAtr(prog, tone, toneOfs, &s);
    svmUnpackAdsr(s.f10, s.f12, &adsr);
    adsr.f4 = sustainLevel;
    svmPackAdsr(&adsr, &s.f10, &s.f12);
    svmSetToneAtr(prog, tone, toneOfs, &s);
}
