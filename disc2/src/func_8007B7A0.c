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

void func_8007B7A0(S2 *in, s16 *o1, s16 *o2) {
    s32 t0, t2;
    s16 t1;
    s32 v1;

    t1 = in->fC ? -0x8000 : 0;
    t0 = t1;
    t2 = in->fA ? -0x8000 : 0;
    if (in->f10) {
        t0 = t1 | 0x4000;
    }
    if (in->fE) {
        t0 |= 0x20;
    }
    v1 = t2 | ((in->f0 << 8) & 0x7F00);
    v1 |= (in->f2 << 4) & 0xF0;
    v1 |= in->f4 & 0xF;
    t0 = t0 | ((in->f6 << 6) & 0x1FC0) | (in->f8 & 0x1F);
    *o1 = v1;
    *o2 = t0;
}
