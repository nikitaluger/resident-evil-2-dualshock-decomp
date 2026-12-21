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

/**
 * Sets the texture-language bits in GT3 and GT4 model primitive tpage fields based on the selected
 * language.
 */
void setModelPrimLangBits(ArgCtx8002 *primGroup, s32 arg1) {
    GT3Ctx8002 *gt3;
    GT4Ctx8002 *gt4;
    s32 lang;
    s32 count;

    lang = arg1;
    gt3 = primGroup->f08;
    count = primGroup->f04->cnt * 2;
    gt4 = primGroup->f10;
    while (count--) {
        arg1 = lang << 5;
        gt3->f1A = (gt3->f1A & 0xFF9F) | arg1;
        gt3++;
    }
    count = primGroup->f0C->cnt * 2;
    while (count--) {
        arg1 = lang << 5;
        gt4->f1A = (gt4->f1A & 0xFF9F) | arg1;
        gt4++;
    }
}
