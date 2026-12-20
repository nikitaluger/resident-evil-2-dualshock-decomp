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

void Texture_Move(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus);
void applyShapeAnimationBlend();
void RotMatrix(s16 *arg0, void *arg1);

/**
 * Per-object model texture animation callback. It snapshots the part transform fields into the
 * animation state, rebuilds the rotation matrix, retargets three textured regions to the current
 * page/CLUT and blends both sub-parts' shape animation; when flag 0x200 is set it switches in the
 * alternate CLUT (0x1000) and marks the part dirty (0x100).
 */
void updateModelTextureAnimation(A0 *arg0) {
    S0 *work;
    s32 src74;
    s32 src94;
    s32 src2C;
    s32 src30;
    s32 src34;
    S0 *work2;
    S0 *work3;

    work = arg0->m198;
    src74 = work->m74;
    src94 = work->m94;
    src2C = work->m2C;
    src30 = work->m30;
    src34 = work->m34;
    work->mA14 = 0;
    work->mA7C = 0;
    work->mA7E = 0;
    work->mA80 = 0;
    work->mA88 = src74;
    work->mAA8 = src94;
    work->mA40 = src2C;
    work->mA44 = src30;
    work->mA48 = src34;
    RotMatrix(&work->mA7C, &work->mA2C);

    work2 = arg0->m198;
    Texture_Move((u8 *)work2 + 4, arg0->m104 + 1, 0, arg0->m105 + 0x1E1);
    Texture_Move((u8 *)arg0->m198 + 0x610, arg0->m104 + 1, 0, arg0->m105 + 0x1E1);
    Texture_Move((u8 *)arg0->m198 + 0x814, arg0->m104 + 1, 0, arg0->m105 + 0x1E1);

    work2 = arg0->m198;
    work2->m88->mC = 0;
    applyShapeAnimationBlend(arg0, work2);

    work2 = arg0->m198;
    work2->mA9C->mC = 0;
    applyShapeAnimationBlend(arg0, (u8 *)work2 + 0xA14);

    if (arg0->m10E & 0x200) {
        work2 = arg0->m198;
        work2->m88->mC = 0x1000;
        applyShapeAnimationBlend(arg0, work2);

        work3 = arg0->m198;
        work3->mA14 |= 1;
        work3->mA9C->mC = 0x1000;
        applyShapeAnimationBlend(arg0, (u8 *)work3 + 0xA14);
        arg0->m10E |= 0x100;
    }
}
