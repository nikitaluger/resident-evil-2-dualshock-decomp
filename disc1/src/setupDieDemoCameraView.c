typedef struct {
    u8 pad0[1];
    s8 f1;
    u8 pad2[2];
    s8 f4;
    s8 f5;
    s8 f6;
    s8 f7;
    s8 f8;
    s8 f9;
    u8 fA;
    u8 fB;
    u8 fC;
    u8 padD[3];
    s16 f10;
    s16 f12;
    s16 f14;
    u8 pad16[6];
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
    u8 pad24[2];
    s16 f26;
} Unk80190D7C; /* size 0x28 */

typedef struct {
    u8 pad0[0x2C];
    Unk80190D7C *unk2C;
} UnkD800CE324;

typedef struct {
    u8 pad0[0x5C];
    s32 f5C;
    s32 f60;
    s32 f64;
} UnkD800CFD90;

extern UnkD800CE324 *pRoom;
extern UnkD800CFD90 *D_800CFD90;
extern s16 gCutNo;
extern s32 dieDemo[];
extern s32 D_8019388C;

void setupDieDemoCameraView(void) {
    Unk80190D7C *p;
    UnkD800CFD90 *q;
    s32 tmp;
    s32 tmp2;

    p = &pRoom->unk2C[gCutNo];
    q = D_800CFD90;

    p->f1C = dieDemo[0x73] + 0x1F4;
    do { p->f1E = *(s32 *)0x8019388C + 0xBB8;
    tmp2 = dieDemo[0x75];
    p->fA = 0x84;
    p->fB = 0x84;
    p->fC = 0x84;
    p->f26 = 0x1F40;
    p->f20 = tmp2 + 0x1F4;
    p->f10 = q->f5C;
    p->f12 = q->f60 - 0x12C;
    tmp = q->f64; } while (0);
    p->f4 = 0x78;
    p->f5 = 0x78;
    p->f6 = 0x78;
    p->f22 = 0xFA0;
    p->f1 = 0;
    p->f7 = 0;
    p->f8 = 0;
    p->f9 = 0;
    p->f14 = tmp;
}
