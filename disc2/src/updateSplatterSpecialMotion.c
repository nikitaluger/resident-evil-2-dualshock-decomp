/* identical to func_8006704C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct S88_ S88;
struct S88_ {
    u8 pad[0x10];
    u16 f10;
};

typedef struct S198_ S198;
struct S198_ {
    u8 pad00[4];
    u8 f04[0x44];
    u8 f48[0x40];
    S88 *f88;
    u8 pad8C[0x564 - 0x8C];
    u8 f564[0xA8];
    s32 f60C;
    u8 f610[0xA8];
    s32 f6B8;
    u8 f6BC[0xA8];
    s32 f764;
    u8 pad768[0x814 - 0x768];
    u8 f814[0xAC];
    u8 f8C0[0x100];
    u8 pad9C0[0xAC0 - 0x9C0];
    s32 fAC0;
    u8 padAC4[0xB48 - 0xAC4];
    S88 *fB48;
};

typedef union UWord_ {
    s32 w;
    u8 b[4];
} UWord;

typedef struct SMain_ SMain;
struct SMain_ {
    u8 pad00[6];
    u8 f6;
    u8 pad07[0x6F];
    s16 f76;
    u8 pad78[0x8C];
    u8 f104;
    u8 f105;
    u8 pad106[0x46];
    UWord f14C;
    u8 pad150[8];
    s16 f158;
    u8 pad15A[0x10];
    s8 f16A;
    s8 f16B;
    u8 pad16C[0x24];
    s32 f190;
    s32 f194;
    S198 *f198;
};

typedef struct { u8 b[0x21]; } T0;
typedef struct { u8 b[0xC]; } T1;
typedef struct { u8 b[0xE]; } T2;
typedef struct { u8 b[5]; } T3;

extern T0 D_80011A58;
extern T1 D_80011A7C;
extern T2 D_80011A88;
extern T3 D_80011A98;
extern SMain *g_pSMain;

void applySaDataToParts(SMain *s, void *p);
s32 espCall(s32 a0, s32 a1, void *a2, void *a3);
void textureMoveAll(u8 *p, u16 tex, u32 mv, s16 clut);
void textureMoveGt3(u8 *p, u16 tex, u32 mv, s16 clut, u8 *poly);
void textureMoveGt4(u8 *p, u16 tex, u32 mv, s16 clut, u8 *poly);
u32 advanceAnimationFrame(u8 *a0, u32 a1, u32 a2, u32 a3);

/**
 * State machine for the enemy splatter (blood spray) special motion. On its first frame it arms the
 * two splatter parts, sets their scale and emits the initial sounds; afterwards it fades the parts,
 * retargets their textures, emits further sounds at scripted frame times and advances the animation
 * until the effect ends.
 */
void updateSplatterSpecialMotion(SMain *s2) {
    s16 v18[3];
    u8 buf[0x4D] __attribute__((aligned(4)));
    s32 a;
    s32 b;
    S198 *p;
    S198 *p2;
    S198 *p3;
    S198 *p4;

    *(T0 *)&buf[0x00] = D_80011A58;
    *(T1 *)&buf[0x28] = D_80011A7C;
    *(T2 *)&buf[0x38] = D_80011A88;
    *(T3 *)&buf[0x48] = D_80011A98;

    a = s2->f190;
    b = s2->f194;

    switch (s2->f6) {
    case 0: {
        s16 m;

        p3 = s2->f198;
        s2->f14C.w = 0xF0000;
        s2->f6 = 1;
        p3->fAC0 |= 1;
        p = s2->f198;
        p->f88->f10 = 0x200;
        applySaDataToParts(s2, p);
        p2 = s2->f198;
        p2->fB48->f10 = 0x200;
        applySaDataToParts(s2, &p2->fAC0);
        p = s2->f198;
        v18[0] = 0xC8;
        v18[1] = -0x190;
        m = -0xC8;
        v18[2] = m;
        espCall(0x1770, s2->f76, p->f48, v18);
        v18[0] = 0x96;
        v18[1] = -0x15E;
        v18[2] = m;
        espCall(0x1770, s2->f76 + 0x800, p->f48, v18);
        s2->f158 = 0;
        s2->f16A = 5;
        s2->f16B = 0;
        p3 = s2->f198;
        p3->f60C |= 0x8000;
        p3 = s2->f198;
        p3->f6B8 |= 0x8000;
        p3 = s2->f198;
        p3->f764 |= 0x8000;
    }
    case 1: {
        if (s2->f14C.b[1] < 0x2A) {
            if ((s2->f14C.b[1] & 3) == 0) {
                p = s2->f198;
                v18[0] = 0xC8;
                v18[1] = s2->f158 * 0x1E - 0x190;
                v18[2] = s2->f158 * 0xF - 0xC8;
                espCall(0x10BB8, s2->f76, p->f48, v18);
                v18[0] = 0x64;
                v18[1] = s2->f158 * 0x19 - 0x15E;
                v18[2] = s2->f158 * 0xF - 0xC8;
                espCall(0x1388, s2->f76 + 0x800, p->f48, v18);
                s2->f158++;
            }
        }
        if (s2->f14C.b[1] < 0x2A) {
            if (s2->f16A >= 4) {
                p = s2->f198;
                p->f88->f10 += 0xC8;
                applySaDataToParts(s2, p);
                p2 = s2->f198;
                p2->fB48->f10 += 0xC8;
                applySaDataToParts(s2, &p2->fAC0);
            } else {
                p = s2->f198;
                p->f88->f10 -= 0x50;
                applySaDataToParts(s2, p);
                p2 = s2->f198;
                p2->fB48->f10 -= 0x50;
                applySaDataToParts(s2, &p2->fAC0);
            }
            {
                u8 v = s2->f16A;
                s2->f16A = v - 1;
                if (v == 0) s2->f16A = 5;
            }
        }
        if (s2->f14C.b[1] == 0x28) {
            p = s2->f198;
            textureMoveAll(p->f04, s2->f104 + 2, 0, s2->f105 + 0x1E2);
        }
        if (s2->f14C.b[1] == 0x32) {
            u8 *q;

            q = s2->f198->f564;
            textureMoveGt3(q, s2->f104 + 2, 0xC0FFFA, s2->f105 + 0x1E2, &buf[0x00]);
            textureMoveGt4(q, s2->f104 + 2, 0xC0FFFA, s2->f105 + 0x1E2, &buf[0x28]);
            textureMoveGt3(q, s2->f104 + 2, 0x2F0000, s2->f105 + 0x1E2, &buf[0x38]);
            textureMoveGt4(q, s2->f104 + 2, 0x2F0000, s2->f105 + 0x1E2, &buf[0x48]);
            textureMoveAll(s2->f198->f610, s2->f104 + 2, 0, s2->f105 + 0x1E2);
            textureMoveAll(s2->f198->f6BC, s2->f104 + 2, 0, s2->f105 + 0x1E2);
            textureMoveAll(s2->f198->f814, s2->f104 + 2, 0, s2->f105 + 0x1E2);
            textureMoveAll(s2->f198->f8C0, s2->f104 + 2, 0, s2->f105 + 0x1E2);
        }
        if (s2->f14C.b[1] >= 0x33 && s2->f16B == 0) {
            p = s2->f198;
            p->f88->f10 += 0xC8;
            if ((s16)p->f88->f10 > 0x1000) {
                p->f88->f10 = 0x1000;
                s2->f16B = 1;
            }
            applySaDataToParts(s2, p);
            p4 = s2->f198;
            p4->fB48->f10 += 0xC8;
            p = (S198 *)((u8 *)p4 + 0xAC0);
            if ((s16)p4->fB48->f10 > 0x1000) {
                p4->fB48->f10 = 0x1000;
            }
            applySaDataToParts(s2, p);
        }
        if ((u32)(s2->f14C.b[1] - 0x24) < 0x13 && (s2->f14C.b[1] & 3) == 0) {
            p = s2->f198;
            espCall(0x21770, s2->f76, p->f48, 0);
        }
        if (s2->f14C.b[1] == 0x46) {
            g_pSMain->f6 = 5;
        }
        s2->f6 += advanceAnimationFrame((u8 *)s2, a, b, 0x100);
        break;
    }
    case 2:
        s2->f158 = 0x96;
        s2->f6 = 3;
    case 3: {
        if (s2->f158 == 0x82) {
            g_pSMain->f6++;
        }
        if ((u32)(*(u16 *)((u8 *)s2 + 0x158) - 0x78) < 0xA) {
            p = s2->f198;
            p->f88->f10 += 0x64;
            applySaDataToParts(s2, p);
            p2 = s2->f198;
            p2->fB48->f10 += 0x64;
            applySaDataToParts(s2, &p2->fAC0);
        }
        if ((u32)(*(u16 *)((u8 *)s2 + 0x158) - 0x72) < 5) {
            p = s2->f198;
            p->f88->f10 -= 0xC8;
            applySaDataToParts(s2, p);
            p2 = s2->f198;
            p2->fB48->f10 -= 0xC8;
            applySaDataToParts(s2, &p2->fAC0);
        }
        if ((u32)(*(u16 *)((u8 *)s2 + 0x158) - 0x67) < 0xA) {
            p = s2->f198;
            p->f88->f10 += 0x50;
            applySaDataToParts(s2, p);
            p2 = s2->f198;
            p2->fB48->f10 += 0x50;
            applySaDataToParts(s2, &p2->fAC0);
        }
        if ((u32)(*(u16 *)((u8 *)s2 + 0x158) - 0x61) < 5) {
            p = s2->f198;
            p->f88->f10 -= 0xA0;
            applySaDataToParts(s2, p);
            p2 = s2->f198;
            p2->fB48->f10 -= 0xA0;
            applySaDataToParts(s2, &p2->fAC0);
        }
        {
            u16 v = *(u16 *)((u8 *)s2 + 0x158);

            if ((u32)(v - 0x74) < 0x18 && (v & 7) == 0) {
                p = s2->f198;
                espCall(0x20FA0, s2->f76, p->f48, 0);
                v = *(u16 *)((u8 *)s2 + 0x158);
            }
            s2->f158 = v - 1;
            if (v == 0) {
                s2->f6 = 4;
                g_pSMain->f6++;
            }
        }
        break;
    }
    case 4:
        break;
    }
}
