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

s32 Texture_Move(void *, u8, s32, s32);
void applyShapeAnimationBlend(void *, void *, ...);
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
 * Updates an enemy model part set for one frame: it copies part 0's position and colour data into part
 * 16, rotates part 16's matrix, moves the texture blocks of five parts, and blends shape-animation
 * weights for parts 0 and 16. When the model type flag 0x200 is set it also applies the full
 * texture-move set and marks part 16 as dirty; flag 0x800 first saves part 15's TMD/packet pointers
 * into part 11.
 */
void updateModelParts(void *work) {
    s32 srcOyaParts;
    s32 srcPosX;
    s32 srcPolyRgb;
    s32 srcPosY;
    s32 srcPosZ;
    void *pPartsAnim2;
    void *pSaHead;
    void *pParts;
    void *pPartsInit;
    void *pPartsTmp;
    void *pPartsAnim;

    M2C_FIELD((((Rec_func_8005D85C_arg0 *) work)->m198), s32 *, 0xA14) = 0;
    if ((((Rec_func_8005D85C_arg0 *) work)->m10E) & 0x800) {
        pParts = (((Rec_func_8005D85C_arg0 *) work)->m198);
        (((Rec_func_8005D85C_temp_v0 *) pParts)->mA14) = 0;
        (((Rec_func_8005D85C_temp_v0 *) pParts)->m76C) = (s32) (((Rec_func_8005D85C_temp_v0 *) pParts)->mA1C);
        (((Rec_func_8005D85C_temp_v0 *) pParts)->m774) = (s32) (((Rec_func_8005D85C_temp_v0 *) pParts)->mA24);
        (((Rec_func_8005D85C_temp_v0 *) pParts)->m764) = 1;
        (((Rec_func_8005D85C_temp_v0 *) pParts)->m770) = (s32) (((Rec_func_8005D85C_temp_v0 *) pParts)->mA20);
        (((Rec_func_8005D85C_temp_v0 *) pParts)->m778) = (s32) (((Rec_func_8005D85C_temp_v0 *) pParts)->mA28);
    }
    pPartsInit = (((Rec_func_8005D85C_arg0 *) work)->m198);
    srcPolyRgb = (((Rec_func_8005D85C_temp_v0_2 *) pPartsInit)->m74);
    srcOyaParts = (((Rec_func_8005D85C_temp_v0_2 *) pPartsInit)->m94);
    srcPosX = (((Rec_func_8005D85C_temp_v0_2 *) pPartsInit)->m2C);
    srcPosY = (((Rec_func_8005D85C_temp_v0_2 *) pPartsInit)->m30);
    srcPosZ = (((Rec_func_8005D85C_temp_v0_2 *) pPartsInit)->m34);
    (((Rec_func_8005D85C_temp_v0_2 *) pPartsInit)->mAC0) = 0;
    (((Rec_func_8005D85C_temp_v0_2 *) pPartsInit)->mB28) = 0;
    (((Rec_func_8005D85C_temp_v0_2 *) pPartsInit)->mB2A) = 0;
    (((Rec_func_8005D85C_temp_v0_2 *) pPartsInit)->mB2C) = 0;
    (((Rec_func_8005D85C_temp_v0_2 *) pPartsInit)->mB34) = srcPolyRgb;
    (((Rec_func_8005D85C_temp_v0_2 *) pPartsInit)->mB54) = srcOyaParts;
    (((Rec_func_8005D85C_temp_v0_2 *) pPartsInit)->mAEC) = srcPosX;
    (((Rec_func_8005D85C_temp_v0_2 *) pPartsInit)->mAF0) = srcPosY;
    (((Rec_func_8005D85C_temp_v0_2 *) pPartsInit)->mAF4) = srcPosZ;
    RotMatrix((u8*)pPartsInit + 0xB28,  (u8*)pPartsInit + 0xAD8);
    pPartsAnim = (((Rec_func_8005D85C_arg0 *) work)->m198);
    Texture_Move((u8*)pPartsAnim + 4, (((Rec_func_8005D85C_arg0 *) work)->m104), 0, (((Rec_func_8005D85C_arg0 *) work)->m105) + 0x1E0);
    Texture_Move((u8*)(((Rec_func_8005D85C_arg0 *) work)->m198) + 0x610, (((Rec_func_8005D85C_arg0 *) work)->m104), 0, (((Rec_func_8005D85C_arg0 *) work)->m105) + 0x1E0);
    Texture_Move((u8*)(((Rec_func_8005D85C_arg0 *) work)->m198) + 0x6BC, (((Rec_func_8005D85C_arg0 *) work)->m104), 0, (((Rec_func_8005D85C_arg0 *) work)->m105) + 0x1E0);
    Texture_Move((u8*)(((Rec_func_8005D85C_arg0 *) work)->m198) + 0x814, (((Rec_func_8005D85C_arg0 *) work)->m104), 0, (((Rec_func_8005D85C_arg0 *) work)->m105) + 0x1E0);
    Texture_Move((u8*)(((Rec_func_8005D85C_arg0 *) work)->m198) + 0x8C0, (((Rec_func_8005D85C_arg0 *) work)->m104), 0, (((Rec_func_8005D85C_arg0 *) work)->m105) + 0x1E0);
    pPartsAnim = (((Rec_func_8005D85C_arg0 *) work)->m198);
    M2C_FIELD((((Rec_func_8005D85C_temp_v1_2 *) pPartsAnim)->m88), s16 *, 0x10) = 0;
    applyShapeAnimationBlend(work, pPartsAnim);
    pPartsAnim2 = (((Rec_func_8005D85C_arg0 *) work)->m198);
    M2C_FIELD((((Rec_func_8005D85C_temp_a1 *) pPartsAnim2)->mB48), s16 *, 0x10) = 0;
    applyShapeAnimationBlend(work, (u8*)pPartsAnim2 + 0xAC0);
    if ((((Rec_func_8005D85C_arg0 *) work)->m10E) & 0x200) {
        pPartsAnim = (((Rec_func_8005D85C_arg0 *) work)->m198);
        M2C_FIELD((((Rec_func_8005D85C_temp_v1_2 *) pPartsAnim)->m88), s16 *, 0x10) = 0x1000;
        applyShapeAnimationBlend(work, pPartsAnim);
        pPartsAnim = (((Rec_func_8005D85C_arg0 *) work)->m198);
        pSaHead = (((Rec_func_8005D85C_temp_v1_3 *) pPartsAnim)->mB48);
        (((Rec_func_8005D85C_temp_v1_3 *) pPartsAnim)->mAC0) = (s32) ((((Rec_func_8005D85C_temp_v1_3 *) pPartsAnim)->mAC0) | 1);
        (((Rec_func_8005D85C_temp_a2_2 *) pSaHead)->m10) = 0x1000;
        applyShapeAnimationBlend(work, (u8*)pPartsAnim + 0xAC0, pSaHead);
        applyModelTextureMoves(work);
    }
}
