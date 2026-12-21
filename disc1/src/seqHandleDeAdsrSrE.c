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
    u8 pad[6];
    s16 f2;
    u8 pad2[4];
    s16 fA;
    u8 pad3[4];
} S2;

void svmGetToneAtr(s16 a0, s16 a1, s16 a2, S784 *s);
void unpackSPUEnvelope(u16 a0, u16 a1, S2 *out);
void packAdsr(S2 *in, s16 *o1, s16 *o2);
void setVagAtr(s16 a0, s16 a1, s16 a2, S784 *s);

/**
 * Reads the selected tone's VAG attributes, adjusts its ADSR envelope (forces exponential attack and
 * overrides one rate field with the tone's stored parameter), repacks the envelope and writes it back
 * to the tone's VAG record.
 */
void seqHandleDeAdsrSrE(s16 vabId, s16 program, s16 tone, S784 s) {
    S2 adsr;
    s32 toneParam;

    toneParam = s.f24;
    svmGetToneAtr(vabId, program, tone, &s);
    unpackSPUEnvelope(s.f10, s.f12, &adsr);
    adsr.fA = 1;
    adsr.f2 = toneParam;
    packAdsr(&adsr, &s.f10, &s.f12);
    setVagAtr(vabId, program, tone, &s);
}
