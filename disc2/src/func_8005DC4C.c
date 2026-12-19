/* identical to func_8005DC74 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    char pad0[0x104];
    u8 m104;
    u8 m105;
    char pad106[0x8];
    u16 m10E;
    char pad110[0x88];
    struct S0 *m198;
} A0;

typedef struct {
    char pad0[0xC];
    s16 mC;
} S88;

typedef struct {
    char pad0[0x2C];
    s32 m2C;
    s32 m30;
    s32 m34;
    char pad38[0x3C];
    s32 m74;
    char pad78[0x10];
    S88 *m88;
    char pad8C[0x8];
    s32 m94;
    char pad98[0x97C];
    s32 mA14;
    char padA18[0x14];
    char mA2C[1];
    char padA2D[0x13];
    s32 mA40;
    s32 mA44;
    s32 mA48;
    char padA4C[0x30];
    s16 mA7C;
    s16 mA7E;
    s16 mA80;
    char padA82[0x6];
    s32 mA88;
    char padA8C[0x10];
    S88 *mA9C;
    char padAA0[0x8];
    s32 mAA8;
} S0;

void func_80017054(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus);
void func_8004BAC8();
void func_8008E1AC(s16 *arg0, void *arg1);

void func_8005DC4C(A0 *arg0) {
    S0 *p;
    s32 v74;
    s32 v94;
    s32 v2c;
    s32 v30;
    s32 v34;
    S0 *p2;
    S0 *p3;

    p = arg0->m198;
    v74 = p->m74;
    v94 = p->m94;
    v2c = p->m2C;
    v30 = p->m30;
    v34 = p->m34;
    p->mA14 = 0;
    p->mA7C = 0;
    p->mA7E = 0;
    p->mA80 = 0;
    p->mA88 = v74;
    p->mAA8 = v94;
    p->mA40 = v2c;
    p->mA44 = v30;
    p->mA48 = v34;
    func_8008E1AC(&p->mA7C, &p->mA2C);

    p2 = arg0->m198;
    func_80017054((u8 *)p2 + 4, arg0->m104 + 1, 0, arg0->m105 + 0x1E1);
    func_80017054((u8 *)arg0->m198 + 0x610, arg0->m104 + 1, 0, arg0->m105 + 0x1E1);
    func_80017054((u8 *)arg0->m198 + 0x814, arg0->m104 + 1, 0, arg0->m105 + 0x1E1);

    p2 = arg0->m198;
    p2->m88->mC = 0;
    func_8004BAC8(arg0, p2);

    p2 = arg0->m198;
    p2->mA9C->mC = 0;
    func_8004BAC8(arg0, (u8 *)p2 + 0xA14);

    if (arg0->m10E & 0x200) {
        p2 = arg0->m198;
        p2->m88->mC = 0x1000;
        func_8004BAC8(arg0, p2);

        p3 = arg0->m198;
        p3->mA14 |= 1;
        p3->mA9C->mC = 0x1000;
        func_8004BAC8(arg0, (u8 *)p3 + 0xA14);
        arg0->m10E |= 0x100;
    }
}
