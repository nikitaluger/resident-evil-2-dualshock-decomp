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

void textureMoveAll(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus);
void applySaDataToParts();
void RotMatrix(s16 *arg0, void *arg1);

/**
 * Rebuilds the second half of a two-part model from the first half: copies position, super-part and
 * parent-part links, zeroes its rotation and builds its matrix, then re-textures the three TMD
 * sections. It then applies SA blend data to both parts; when actor flag 0x200 is set it applies the
 * full blend weight (0x1000) and marks the actor.
 */
void updateModelTextureAnimation(A0 *arg0) {
    S0 *pParts;
    s32 pSuper;
    s32 pOyaParts;
    s32 posX;
    s32 posY;
    s32 posZ;
    S0 *pParts2;
    S0 *pParts3;

    pParts = arg0->m198;
    pSuper = pParts->m74;
    pOyaParts = pParts->m94;
    posX = pParts->m2C;
    posY = pParts->m30;
    posZ = pParts->m34;
    pParts->mA14 = 0;
    pParts->mA7C = 0;
    pParts->mA7E = 0;
    pParts->mA80 = 0;
    pParts->mA88 = pSuper;
    pParts->mAA8 = pOyaParts;
    pParts->mA40 = posX;
    pParts->mA44 = posY;
    pParts->mA48 = posZ;
    RotMatrix(&pParts->mA7C, &pParts->mA2C);

    pParts2 = arg0->m198;
    textureMoveAll((u8 *)pParts2 + 4, arg0->m104 + 1, 0, arg0->m105 + 0x1E1);
    textureMoveAll((u8 *)arg0->m198 + 0x610, arg0->m104 + 1, 0, arg0->m105 + 0x1E1);
    textureMoveAll((u8 *)arg0->m198 + 0x814, arg0->m104 + 1, 0, arg0->m105 + 0x1E1);

    pParts2 = arg0->m198;
    pParts2->m88->mC = 0;
    applySaDataToParts(arg0, pParts2);

    pParts2 = arg0->m198;
    pParts2->mA9C->mC = 0;
    applySaDataToParts(arg0, (u8 *)pParts2 + 0xA14);

    if (arg0->m10E & 0x200) {
        pParts2 = arg0->m198;
        pParts2->m88->mC = 0x1000;
        applySaDataToParts(arg0, pParts2);

        pParts3 = arg0->m198;
        pParts3->mA14 |= 1;
        pParts3->mA9C->mC = 0x1000;
        applySaDataToParts(arg0, (u8 *)pParts3 + 0xA14);
        arg0->m10E |= 0x100;
    }
}
