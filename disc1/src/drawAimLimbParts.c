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

M2C_UNK jointsTrans(void *, s32, M2C_UNK *);      /* extern */
M2C_UNK CompM(s32, s32, s32);               /* extern */
M2C_UNK RotMatrix(s32, s32);                    /* extern */
M2C_UNK drawPartsModel(void *);                      /* extern */
extern M2C_UNK gAidaJhHead01;
extern M2C_UNK gAidaJhHead12;
extern M2C_UNK gAidaJhHead15;
extern M2C_UNK gAidaJhHead09;
extern M2C_UNK gAidaJhHead0C;

/**
 * Rebuilds the enemy's limb-chain matrices: derives the base rotation matrix from the enemy's facing
 * angles, composes the part work matrices down the chain, transforms the five joint segments
 * (gAidaJhHead01/12/15/09/0C) and draws the parts.
 */
void drawAimLimbParts(void *enemy) {
    volatile u64 scratch[4];
    s32 parts;
    s32 baseM;
    s32 limbM;
    s32 bodyM;

    baseM = enemy + 0x24;
    parts = M2C_FIELD(enemy, s32 *, 0x198);
    RotMatrix(enemy + 0x74, baseM);
    bodyM = parts + 0x48;
    CompM(baseM, parts + 0x18, bodyM);
    limbM = parts + 0xF4;
    CompM(bodyM, parts + 0xC4, limbM);
    CompM(limbM, parts + 0x170, parts + 0x1A0);
    CompM(limbM, parts + 0x374, parts + 0x3A4);
    CompM(bodyM, parts + 0x624, parts + 0x654);
    CompM(bodyM, parts + 0x828, parts + 0x858);
    jointsTrans(enemy, parts, &gAidaJhHead01);
    jointsTrans(enemy, parts, &gAidaJhHead12);
    jointsTrans(enemy, parts, &gAidaJhHead15);
    jointsTrans(enemy, parts, &gAidaJhHead09);
    jointsTrans(enemy, parts, &gAidaJhHead0C);
    drawPartsModel(enemy);
}
