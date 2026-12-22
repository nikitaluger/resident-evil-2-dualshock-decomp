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
extern SMain *gSplatterMain;

void applyShapeAnimationBlend(SMain *s, void *p);
s32 espCall(s32 a0, s32 a1, void *a2, void *a3);
void Texture_Move(u8 *p, u16 tex, u32 mv, s16 clut);
void Texture_Move_GT3(u8 *p, u16 tex, u32 mv, s16 clut, u8 *poly);
void Texture_Move_GT4(u8 *p, u16 tex, u32 mv, s16 clut, u8 *poly);
u32 updateMotionSequence(u8 *a0, u32 a1, u32 a2, u32 a3);

void updateSplatterSpecialMotion(SMain *s) {
    s16 v18[3];
    u8 buf[0x4D] __attribute__((aligned(4)));
    s32 seqA;
    s32 seqB;
    S198 *anim;
    S198 *anim2;
    S198 *anim3;
    S198 *anim4;

    *(T0 *)&buf[0x00] = D_80011A58;
    *(T1 *)&buf[0x28] = D_80011A7C;
    *(T2 *)&buf[0x38] = D_80011A88;
    *(T3 *)&buf[0x48] = D_80011A98;

    seqA = s->f190;
    seqB = s->f194;

    switch (s->f6) {
    case 0: {
        s16 negZ;

        anim3 = s->f198;
        s->f14C.w = 0xF0000;
        s->f6 = 1;
        anim3->fAC0 |= 1;
        anim = s->f198;
        anim->f88->f10 = 0x200;
        applyShapeAnimationBlend(s, anim);
        anim2 = s->f198;
        anim2->fB48->f10 = 0x200;
        applyShapeAnimationBlend(s, &anim2->fAC0);
        anim = s->f198;
        v18[0] = 0xC8;
        v18[1] = -0x190;
        negZ = -0xC8;
        v18[2] = negZ;
        espCall(0x1770, s->f76, anim->f48, v18);
        v18[0] = 0x96;
        v18[1] = -0x15E;
        v18[2] = negZ;
        espCall(0x1770, s->f76 + 0x800, anim->f48, v18);
        s->f158 = 0;
        s->f16A = 5;
        s->f16B = 0;
        anim3 = s->f198;
        anim3->f60C |= 0x8000;
        anim3 = s->f198;
        anim3->f6B8 |= 0x8000;
        anim3 = s->f198;
        anim3->f764 |= 0x8000;
    }
    case 1: {
        if (s->f14C.b[1] < 0x2A) {
            if ((s->f14C.b[1] & 3) == 0) {
                anim = s->f198;
                v18[0] = 0xC8;
                v18[1] = s->f158 * 0x1E - 0x190;
                v18[2] = s->f158 * 0xF - 0xC8;
                espCall(0x10BB8, s->f76, anim->f48, v18);
                v18[0] = 0x64;
                v18[1] = s->f158 * 0x19 - 0x15E;
                v18[2] = s->f158 * 0xF - 0xC8;
                espCall(0x1388, s->f76 + 0x800, anim->f48, v18);
                s->f158++;
            }
        }
        if (s->f14C.b[1] < 0x2A) {
            if (s->f16A >= 4) {
                anim = s->f198;
                anim->f88->f10 += 0xC8;
                applyShapeAnimationBlend(s, anim);
                anim2 = s->f198;
                anim2->fB48->f10 += 0xC8;
                applyShapeAnimationBlend(s, &anim2->fAC0);
            } else {
                anim = s->f198;
                anim->f88->f10 -= 0x50;
                applyShapeAnimationBlend(s, anim);
                anim2 = s->f198;
                anim2->fB48->f10 -= 0x50;
                applyShapeAnimationBlend(s, &anim2->fAC0);
            }
            {
                u8 flag = s->f16A;
                s->f16A = flag - 1;
                if (flag == 0) s->f16A = 5;
            }
        }
        if (s->f14C.b[1] == 0x28) {
            anim = s->f198;
            Texture_Move(anim->f04, s->f104 + 2, 0, s->f105 + 0x1E2);
        }
        if (s->f14C.b[1] == 0x32) {
            u8 *texPtr;

            texPtr = s->f198->f564;
            Texture_Move_GT3(texPtr, s->f104 + 2, 0xC0FFFA, s->f105 + 0x1E2, &buf[0x00]);
            Texture_Move_GT4(texPtr, s->f104 + 2, 0xC0FFFA, s->f105 + 0x1E2, &buf[0x28]);
            Texture_Move_GT3(texPtr, s->f104 + 2, 0x2F0000, s->f105 + 0x1E2, &buf[0x38]);
            Texture_Move_GT4(texPtr, s->f104 + 2, 0x2F0000, s->f105 + 0x1E2, &buf[0x48]);
            Texture_Move(s->f198->f610, s->f104 + 2, 0, s->f105 + 0x1E2);
            Texture_Move(s->f198->f6BC, s->f104 + 2, 0, s->f105 + 0x1E2);
            Texture_Move(s->f198->f814, s->f104 + 2, 0, s->f105 + 0x1E2);
            Texture_Move(s->f198->f8C0, s->f104 + 2, 0, s->f105 + 0x1E2);
        }
        if (s->f14C.b[1] >= 0x33 && s->f16B == 0) {
            anim = s->f198;
            anim->f88->f10 += 0xC8;
            if ((s16)anim->f88->f10 > 0x1000) {
                anim->f88->f10 = 0x1000;
                s->f16B = 1;
            }
            applyShapeAnimationBlend(s, anim);
            anim4 = s->f198;
            anim4->fB48->f10 += 0xC8;
            anim = (S198 *)((u8 *)anim4 + 0xAC0);
            if ((s16)anim4->fB48->f10 > 0x1000) {
                anim4->fB48->f10 = 0x1000;
            }
            applyShapeAnimationBlend(s, anim);
        }
        if ((u32)(s->f14C.b[1] - 0x24) < 0x13 && (s->f14C.b[1] & 3) == 0) {
            anim = s->f198;
            espCall(0x21770, s->f76, anim->f48, 0);
        }
        if (s->f14C.b[1] == 0x46) {
            gSplatterMain->f6 = 5;
        }
        s->f6 += updateMotionSequence((u8 *)s, seqA, seqB, 0x100);
        break;
    }
    case 2:
        s->f158 = 0x96;
        s->f6 = 3;
    case 3: {
        if (s->f158 == 0x82) {
            gSplatterMain->f6++;
        }
        if ((u32)(*(u16 *)((u8 *)s + 0x158) - 0x78) < 0xA) {
            anim = s->f198;
            anim->f88->f10 += 0x64;
            applyShapeAnimationBlend(s, anim);
            anim2 = s->f198;
            anim2->fB48->f10 += 0x64;
            applyShapeAnimationBlend(s, &anim2->fAC0);
        }
        if ((u32)(*(u16 *)((u8 *)s + 0x158) - 0x72) < 5) {
            anim = s->f198;
            anim->f88->f10 -= 0xC8;
            applyShapeAnimationBlend(s, anim);
            anim2 = s->f198;
            anim2->fB48->f10 -= 0xC8;
            applyShapeAnimationBlend(s, &anim2->fAC0);
        }
        if ((u32)(*(u16 *)((u8 *)s + 0x158) - 0x67) < 0xA) {
            anim = s->f198;
            anim->f88->f10 += 0x50;
            applyShapeAnimationBlend(s, anim);
            anim2 = s->f198;
            anim2->fB48->f10 += 0x50;
            applyShapeAnimationBlend(s, &anim2->fAC0);
        }
        if ((u32)(*(u16 *)((u8 *)s + 0x158) - 0x61) < 5) {
            anim = s->f198;
            anim->f88->f10 -= 0xA0;
            applyShapeAnimationBlend(s, anim);
            anim2 = s->f198;
            anim2->fB48->f10 -= 0xA0;
            applyShapeAnimationBlend(s, &anim2->fAC0);
        }
        {
            u16 flag = *(u16 *)((u8 *)s + 0x158);

            if ((u32)(flag - 0x74) < 0x18 && (flag & 7) == 0) {
                anim = s->f198;
                espCall(0x20FA0, s->f76, anim->f48, 0);
                flag = *(u16 *)((u8 *)s + 0x158);
            }
            s->f158 = flag - 1;
            if (flag == 0) {
                s->f6 = 4;
                gSplatterMain->f6++;
            }
        }
        break;
    }
    case 4:
        break;
    }
}
