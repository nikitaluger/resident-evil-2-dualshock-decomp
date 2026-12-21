/* identical to func_8007B7E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    s16 f10;
} S2;

/**
 * Packs ADSR envelope fields into the two SPU ADSR register words.
 */
void svmPackAdsr(S2 *adsr, s16 *outLo, s16 *outHi) {
    s32 hi, arMode;
    s16 rrMode;
    s32 lo;

    rrMode = adsr->fC ? -0x8000 : 0;
    hi = rrMode;
    arMode = adsr->fA ? -0x8000 : 0;
    if (adsr->f10) {
        hi = rrMode | 0x4000;
    }
    if (adsr->fE) {
        hi |= 0x20;
    }
    lo = arMode | ((adsr->f0 << 8) & 0x7F00);
    lo |= (adsr->f2 << 4) & 0xF0;
    lo |= adsr->f4 & 0xF;
    hi = hi | ((adsr->f6 << 6) & 0x1FC0) | (adsr->f8 & 0x1F);
    *outLo = lo;
    *outHi = hi;
}
