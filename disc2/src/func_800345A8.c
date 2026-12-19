/* identical to func_8003458C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct S39_Obj {
    s32 m0;
    u8 pad4[0x14C - 4];
    s32 m14C;
    u8 pad150[0x180 - 0x150];
    s32 m180;
    s32 m184;
    u8 pad188[0x198 - 0x188];
    s32 m198;
    u8 pad19C[0x204 - 0x19C];
    void (*fp204)(void *);
    void (*fp208)(void *);
} S39_Obj;

typedef struct S39_G2 {
    u8 pad0[0x2];
    u16 f02;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    u8 f3C;
    u8 f3D;
    u8 f3E;
    u8 f3F;
    s32 f40;
    s32 f44;
} S39_G2;

typedef struct Blk32_t {
    s32 w[8];
} Blk32_t;

extern S39_Obj *D_800CFDCC;
extern Blk32_t D_800DCB60;
extern S39_G2 D_800DCB98;
extern s32 D_800DCBB8;
extern s16 D_800DCBBC;
extern u16 D_800DCBBE;
extern s32 D_800DCBC0;
extern u8 D_800DCBD4;
extern u8 D_800DCBD5;
extern u8 D_800DCBD7;

s32 func_8008CC7C(s32 arg0);
s32 func_8008CD48(s32 arg0);
void func_80076C68(void *arg0, void *arg1);
void func_8008DDDC(s32 arg0);

void func_800345A8(void) {
    s32 s0;
    s32 s1;
    S39_G2 *s2;
    S39_G2 *s3;
    s32 *s4;
    s32 s5;

    {
        u8 v1;
        u8 v0;
        v1 = D_800DCBD5;
        v0 = D_800DCBD4;
        s0 = (((v1 - v0) << 11) / v1) - 0x400;
    }

    s4 = (s32 *)(D_800CFDCC->m198 + 0x48);
    s5 = func_8008CC7C(s0) + 0x1000;

    s3 = &D_800DCB98;
    s2 = s3;
    s1 = D_800DCBBC - ((D_800DCBBE * s5) >> 13);

    s1 &= 0xFFF;
    if (D_800DCBD7 & 0x40) {
        if (D_800DCBD4 == 0x50) {
            D_800DCBC0 = D_800DCBC0 / 2;
        }
        D_800DCBB8 = ((D_800DCBC0 * (func_8008CD48(s0 * 3 + 0xC00) + 0x1000)) >> 12) + 0x9C4;
    } else {
        D_800DCBB8 = D_800DCBB8 - D_800DCBC0;
    }

    s3->f04 = s2->f40 + ((s2->f20 * func_8008CD48(s1)) >> 12);

    s3->f0C = s2->f44 + ((s2->f20 * func_8008CC7C(s1)) >> 12);
    s3->f08 = s2->f34 + ((s2->f2C * s5) >> 13);

    s2->f40 += (s4[5] - s2->f40) / 30;
    s2->f44 += (s4[7] - s2->f44) / 30;
    s3->f10 += (s4[5] - s3->f10) / 30;

    {
        s32 v;
        
        v = s4[7];
        
        s3->f14 = s2->f38 + (((s32)(s2->f30 * s5)) >> 13);
        (s3->f18) += (v - (s3->f18)) / 30;
        s3->f18 = (s3->f18);
    }

    func_80076C68(&s3->f04, &s3->f10);

    if ((u16)(s3->f02 >> 7) >= 0xD1) {
        s3->f02 = s3->f02 - 0x80;
    }

    func_8008DDDC((u16)s3->f02 >> 7);

    gte_SetRotMatrix(D_800DCB60.w);
    gte_SetTransMatrix(D_800DCB60.w);
}
