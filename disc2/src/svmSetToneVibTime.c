/* identical to func_8007BE44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad[9];
    u8 f9;
    u8 pad1[0x10 - 0xA];
    s16 f10;
    s16 f12;
    u8 pad2[0x24 - 0x14];
    u8 f24;
    u8 pad3[3];
} S784;

typedef struct {
    u8 b[0x12];
} S2;

void svmGetToneAtr(s16 a0, s16 a1, s16 a2, S784 *s);
void svmPackAdsr(S2 *in, s16 *o1, s16 *o2);
void svmSetToneAtr(s16 a0, s16 a1, s16 a2, S784 *s);

/**
 * Loads a tone attribute, applies the requested ADSR fields, repacks ADSR words, and writes it back.
 */
void svmSetToneVibTime(s16 vabId, s16 prog, s16 tone, S784 attr) {
    S2 adsrLocal;
    s32 saved;

    saved = attr.f24;
    svmGetToneAtr(vabId, prog, tone, &attr);
    attr.f9 = saved;
    svmPackAdsr(&adsrLocal, &attr.f10, &attr.f12);
    svmSetToneAtr(vabId, prog, tone, &attr);
}
