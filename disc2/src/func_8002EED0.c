/* identical to Late_set in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad0[0x1A];
    u16 f1A;
    u8 pad1C[0x0C];
} GT3Ctx8002;

typedef struct {
    u8 pad0[0x1A];
    u16 f1A;
    u8 pad1C[0x18];
} GT4Ctx8002;

typedef struct {
    u8 pad0[0x14];
    s32 cnt;
} CntCtx8002;

typedef struct {
    u8 pad0[4];
    CntCtx8002 *f04;
    GT3Ctx8002 *f08;
    CntCtx8002 *f0C;
    GT4Ctx8002 *f10;
} ArgCtx8002;

void func_8002EED0(ArgCtx8002 *arg0, s32 arg1) {
    GT3Ctx8002 *p3;
    GT4Ctx8002 *p4;
    s32 lang;
    s32 i;

    lang = arg1;
    p3 = arg0->f08;
    i = arg0->f04->cnt * 2;
    p4 = arg0->f10;
    while (i--) {
        arg1 = lang << 5;
        p3->f1A = (p3->f1A & 0xFF9F) | arg1;
        p3++;
    }
    i = arg0->f0C->cnt * 2;
    while (i--) {
        arg1 = lang << 5;
        p4->f1A = (p4->f1A & 0xFF9F) | arg1;
        p4++;
    }
}
