/* identical to func_8005D85C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 textureMoveAll(void *, u8, s32, s32);
void applySaDataToParts(void *, void *, ...);
void applyModelTextureMoves(void *);
void RotMatrix(void *,  void *);

typedef struct {
    char pad0[0x104];
    u8 m104;
    u8 m105;
    char pad106[0x8];
    u16 m10E;
    char pad110[0x88];
    void *m198;
} Rec_func_8005D85C_arg0;
typedef struct {
    char pad0[0x764];
    s32 m764;
    char pad768[0x4];
    s32 m76C;
    s32 m770;
    s32 m774;
    s32 m778;
    char pad77C[0x298];
    s32 mA14;
    char padA18[0x4];
    s32 mA1C;
    s32 mA20;
    s32 mA24;
    s32 mA28;
} Rec_func_8005D85C_temp_v0;
typedef struct {
    char pad0[0x2C];
    s32 m2C;
    s32 m30;
    s32 m34;
    char pad38[0x3C];
    s32 m74;
    char pad78[0x1C];
    s32 m94;
    char pad98[0xA28];
    s32 mAC0;
    char padAC4[0x28];
    s32 mAEC;
    s32 mAF0;
    s32 mAF4;
    char padAF8[0x30];
    s16 mB28;
    s16 mB2A;
    s16 mB2C;
    char padB2E[0x6];
    s32 mB34;
    char padB38[0x1C];
    s32 mB54;
} Rec_func_8005D85C_temp_v0_2;
typedef struct {
    char pad0[0x88];
    void *m88;
} Rec_func_8005D85C_temp_v1;
typedef struct {
    char pad0[0xB48];
    void *mB48;
} Rec_func_8005D85C_temp_a1;
typedef struct {
    char pad0[0x88];
    void *m88;
} Rec_func_8005D85C_temp_v1_2;
typedef struct {
    char pad0[0xAC0];
    s32 mAC0;
    char padAC4[0x84];
    void *mB48;
} Rec_func_8005D85C_temp_v1_3;
typedef struct {
    char pad0[0x10];
    s16 m10;
} Rec_func_8005D85C_temp_a2_2;

/**
 * Updates the model parts of an entity: it copies part 15's mesh pointers into part 11 when flag 0x800
 * is set, gives part 16 part 0's position, parent and super pointers, rebuilds part 16's rotation
 * matrix, re-applies the texture moves of parts 0, 9, 10, 12 and 13, and pushes the SA data of parts 0
 * and 16. When flag 0x200 is set it also enables part 16 and re-applies the model texture moves.
 */
void updateModelParts(void *pWork) {
    s32 tmpParent;
    s32 tmpPosX;
    s32 tmpSuper;
    s32 tmpPosY;
    s32 tmpPosZ;
    void *pPart;
    void *pSaData;
    void *pModel;
    void *pParts;
    void *temp_v1;
    void *pPart16;

    M2C_FIELD((((Rec_func_8005D85C_arg0 *) pWork)->m198), s32 *, 0xA14) = 0;
    if ((((Rec_func_8005D85C_arg0 *) pWork)->m10E) & 0x800) {
        pModel = (((Rec_func_8005D85C_arg0 *) pWork)->m198);
        (((Rec_func_8005D85C_temp_v0 *) pModel)->mA14) = 0;
        (((Rec_func_8005D85C_temp_v0 *) pModel)->m76C) = (s32) (((Rec_func_8005D85C_temp_v0 *) pModel)->mA1C);
        (((Rec_func_8005D85C_temp_v0 *) pModel)->m774) = (s32) (((Rec_func_8005D85C_temp_v0 *) pModel)->mA24);
        (((Rec_func_8005D85C_temp_v0 *) pModel)->m764) = 1;
        (((Rec_func_8005D85C_temp_v0 *) pModel)->m770) = (s32) (((Rec_func_8005D85C_temp_v0 *) pModel)->mA20);
        (((Rec_func_8005D85C_temp_v0 *) pModel)->m778) = (s32) (((Rec_func_8005D85C_temp_v0 *) pModel)->mA28);
    }
    pParts = (((Rec_func_8005D85C_arg0 *) pWork)->m198);
    tmpSuper = (((Rec_func_8005D85C_temp_v0_2 *) pParts)->m74);
    tmpParent = (((Rec_func_8005D85C_temp_v0_2 *) pParts)->m94);
    tmpPosX = (((Rec_func_8005D85C_temp_v0_2 *) pParts)->m2C);
    tmpPosY = (((Rec_func_8005D85C_temp_v0_2 *) pParts)->m30);
    tmpPosZ = (((Rec_func_8005D85C_temp_v0_2 *) pParts)->m34);
    (((Rec_func_8005D85C_temp_v0_2 *) pParts)->mAC0) = 0;
    (((Rec_func_8005D85C_temp_v0_2 *) pParts)->mB28) = 0;
    (((Rec_func_8005D85C_temp_v0_2 *) pParts)->mB2A) = 0;
    (((Rec_func_8005D85C_temp_v0_2 *) pParts)->mB2C) = 0;
    (((Rec_func_8005D85C_temp_v0_2 *) pParts)->mB34) = tmpSuper;
    (((Rec_func_8005D85C_temp_v0_2 *) pParts)->mB54) = tmpParent;
    (((Rec_func_8005D85C_temp_v0_2 *) pParts)->mAEC) = tmpPosX;
    (((Rec_func_8005D85C_temp_v0_2 *) pParts)->mAF0) = tmpPosY;
    (((Rec_func_8005D85C_temp_v0_2 *) pParts)->mAF4) = tmpPosZ;
    RotMatrix((u8*)pParts + 0xB28,  (u8*)pParts + 0xAD8);
    pPart16 = (((Rec_func_8005D85C_arg0 *) pWork)->m198);
    textureMoveAll((u8*)pPart16 + 4, (((Rec_func_8005D85C_arg0 *) pWork)->m104), 0, (((Rec_func_8005D85C_arg0 *) pWork)->m105) + 0x1E0);
    textureMoveAll((u8*)(((Rec_func_8005D85C_arg0 *) pWork)->m198) + 0x610, (((Rec_func_8005D85C_arg0 *) pWork)->m104), 0, (((Rec_func_8005D85C_arg0 *) pWork)->m105) + 0x1E0);
    textureMoveAll((u8*)(((Rec_func_8005D85C_arg0 *) pWork)->m198) + 0x6BC, (((Rec_func_8005D85C_arg0 *) pWork)->m104), 0, (((Rec_func_8005D85C_arg0 *) pWork)->m105) + 0x1E0);
    textureMoveAll((u8*)(((Rec_func_8005D85C_arg0 *) pWork)->m198) + 0x814, (((Rec_func_8005D85C_arg0 *) pWork)->m104), 0, (((Rec_func_8005D85C_arg0 *) pWork)->m105) + 0x1E0);
    textureMoveAll((u8*)(((Rec_func_8005D85C_arg0 *) pWork)->m198) + 0x8C0, (((Rec_func_8005D85C_arg0 *) pWork)->m104), 0, (((Rec_func_8005D85C_arg0 *) pWork)->m105) + 0x1E0);
    pPart16 = (((Rec_func_8005D85C_arg0 *) pWork)->m198);
    M2C_FIELD((((Rec_func_8005D85C_temp_v1_2 *) pPart16)->m88), s16 *, 0x10) = 0;
    applySaDataToParts(pWork, pPart16);
    pPart = (((Rec_func_8005D85C_arg0 *) pWork)->m198);
    M2C_FIELD((((Rec_func_8005D85C_temp_a1 *) pPart)->mB48), s16 *, 0x10) = 0;
    applySaDataToParts(pWork, (u8*)pPart + 0xAC0);
    if ((((Rec_func_8005D85C_arg0 *) pWork)->m10E) & 0x200) {
        pPart16 = (((Rec_func_8005D85C_arg0 *) pWork)->m198);
        M2C_FIELD((((Rec_func_8005D85C_temp_v1_2 *) pPart16)->m88), s16 *, 0x10) = 0x1000;
        applySaDataToParts(pWork, pPart16);
        pPart16 = (((Rec_func_8005D85C_arg0 *) pWork)->m198);
        pSaData = (((Rec_func_8005D85C_temp_v1_3 *) pPart16)->mB48);
        (((Rec_func_8005D85C_temp_v1_3 *) pPart16)->mAC0) = (s32) ((((Rec_func_8005D85C_temp_v1_3 *) pPart16)->mAC0) | 1);
        (((Rec_func_8005D85C_temp_a2_2 *) pSaData)->m10) = 0x1000;
        applySaDataToParts(pWork, (u8*)pPart16 + 0xAC0, pSaData);
        applyModelTextureMoves(pWork);
    }
}
