/* identical to func_80056428 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 f0;
    u8 f1;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
} Inner;

typedef struct {
    u8 pad[0x1C];
    Inner *f1C;
} Outer;

typedef struct {
    u8 pad[0x38];
    s32 f38;
    s32 f3C;
    s32 f40;
} Handle;

extern Handle *D_800CFDCC;
extern Handle *D_800CFDD0;
extern Handle *D_800CFDD4[];
extern u8 D_800D02DC[];
s32 func_8005BA00(s32, s32 *, s32, s32);

s32 func_80056400(Outer *arg0) {
    Inner *s0;
    s32 a1;
    s32 a2;
    s32 v1;
    s32 sp10[3];
    s32 a3;
    s32 a0;

    s0 = arg0->f1C;
    a1 = s0->f4;
    a3 = s0->f1;
    a0 = s0->f2;
    a2 = a1 & 0xFF;
    switch (a2) {
    case 0:
        a1 = 0;
        a2 = 0;
        v1 = 0;
        goto after;
    case 1:
        v1 = (s32)D_800CFDCC;
        break;
    case 2:
        v1 = (s32)D_800CFDD0;
        break;
    case 3:
        v1 = (s32)D_800CFDD4[(u32)a1 >> 8];
        break;
    case 4:
        v1 = (s32)(D_800D02DC + ((u32)a1 >> 8) * 504);
        break;
    }
    a1 = *(s32 *)(v1 + 0x38);
    a2 = *(s32 *)(v1 + 0x3C);
    v1 = *(s32 *)(v1 + 0x40);
after:
    sp10[0] = s0->f6 + a1;
    sp10[1] = s0->f8 + a2;
    sp10[2] = s0->fA + v1;
    func_8005BA00((a3 << 24) | ((a0 & 0xFF) << 16) | ((u32)a0 >> 8), sp10, a2, a3);
    arg0->f1C = s0 + 1;
    return 1;
}
