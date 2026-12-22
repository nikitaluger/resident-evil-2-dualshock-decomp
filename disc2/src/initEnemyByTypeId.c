/* identical to func_8003C210 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

u32 advanceAnimationFrame(u8 *, u32, u32, u32); /* matched callee */
s32 checkBitFlag(s32, u32); /* matched callee */
M2C_UNK createKageShadow(u8 *, M2C_UNK, s32, M2C_UNK, void *); /* extern */
M2C_UNK initEnemyAttachedParts(u8 *);                        /* extern */
extern u8 D_800CE5D2;
extern M2C_UNK D_800D47EC;
extern M2C_UNK gCommonFlags;

typedef struct {
    char pad0[0x4];
    s32 m4;
    u8 m8;
    char pad9[0x87];
    s16 m90;
    s16 m92;
    char pad94[0x4];
    s16 m98;
    s16 m9A;
    s16 m9C;
    s16 m9E;
    char padA0[0x6E];
    u16 m10E;
    char pad110[0x3C];
    s32 m14C;
    char pad150[0x30];
    u32 m180;
    u32 m184;
    char pad188[0x10];
    void *m198;
    char pad19C[0x18];
    void *m1B4;
    void *m1B8;
    char pad1BC[0x4];
    s8 m1C0;
    s8 m1C1;
    char pad1C2[0x6];
    s16 m1C8;
    char pad1CA[0x2];
    s16 m1CC;
    char pad1CE[0x2];
    s16 m1D0;
    char pad1D2[0x1];
    s8 m1D3;
} Rec_func_8003C210_arg0;
typedef struct {
    char pad0[0x5F8];
    s16 m5F8;
    s16 m5FA;
    s16 m5FC;
    s16 m5FE;
    s16 m600;
    s16 m602;
} Rec_func_8003C210_temp_v1;
typedef struct {
    char pad0[0xA14];
    s32 mA14;
    char padA18[0x28];
    s32 mA40;
    s32 mA44;
    s32 mA48;
    char padA4C[0x30];
    s16 mA7C;
    s16 mA7E;
    s16 mA80;
    char padA82[0x6];
    void *mA88;
    char padA8C[0x1C];
    void *mAA8;
    s16 mAAC;
    s16 mAAE;
} Rec_func_8003C210_temp_s0;
typedef struct {
    char pad0[0xA14];
    s32 mA14;
    char padA18[0x28];
    s32 mA40;
    s32 mA44;
    s32 mA48;
    char padA4C[0x30];
    s16 mA7C;
    s16 mA7E;
    s16 mA80;
    char padA82[0x6];
    void *mA88;
    char padA8C[0x1C];
    void *mAA8;
    s16 mAAC;
    s16 mAAE;
} Rec_func_8003C210_temp_s0_2;
typedef struct {
    char pad0[0xA14];
    s32 mA14;
    char padA18[0x28];
    s32 mA40;
    s32 mA44;
    s32 mA48;
    char padA4C[0x32];
    s16 mA7E;
    char padA80[0x2C];
    s16 mAAC;
    s16 mAAE;
    char padAB0[0x10];
    s32 mAC0;
    char padAC4[0x28];
    s32 mAEC;
    s32 mAF0;
    s32 mAF4;
    char padAF8[0x32];
    s16 mB2A;
    char padB2C[0x2C];
    s16 mB58;
    s16 mB5A;
    char padB5C[0x10];
    s32 mB6C;
    char padB70[0x28];
    s32 mB98;
    s32 mB9C;
    s32 mBA0;
    char padBA4[0x32];
    s16 mBD6;
    char padBD8[0x2C];
    s16 mC04;
    s16 mC06;
    char padC08[0x10];
    s32 mC18;
    char padC1C[0x28];
    s32 mC44;
    s32 mC48;
    s32 mC4C;
    char padC50[0x32];
    s16 mC82;
    char padC84[0x2C];
    s16 mCB0;
    s16 mCB2;
} Rec_func_8003C210_temp_v0;

/**
 * Initializes an enemy entity's common state, animation frame, hitbox, shadow, and type-specific part
 * slots based on its entity ID.
 */
void initEnemyByTypeId(u8 *entity) {
    s32 shadowHalfZ;
    s32 shadowHalfX;
    u8 entityId;
    void *parts;
    void *partsAlt;
    void *partsTable;
    void *partsBase;

    (((Rec_func_8003C210_arg0 *) entity)->m4) = 1;
    (((Rec_func_8003C210_arg0 *) entity)->m1D0) = 0;
    (((Rec_func_8003C210_arg0 *) entity)->m1CC) = 0;
    (((Rec_func_8003C210_arg0 *) entity)->m1C8) = 0;
    (((Rec_func_8003C210_arg0 *) entity)->m1D3) = 0;
    (((Rec_func_8003C210_arg0 *) entity)->m1B4) = entity;
    (((Rec_func_8003C210_arg0 *) entity)->m1B8) = entity;
    (((Rec_func_8003C210_arg0 *) entity)->m14C) = 2;
    advanceAnimationFrame(entity, (((Rec_func_8003C210_arg0 *) entity)->m180), (((Rec_func_8003C210_arg0 *) entity)->m184), 0x100U);
    shadowHalfX = 0x1F4;
    partsBase = (((Rec_func_8003C210_arg0 *) entity)->m198); { }
    (((Rec_func_8003C210_arg0 *) entity)->m1C1) = 8;
    (((Rec_func_8003C210_arg0 *) entity)->m1C0) = 0;
    (((Rec_func_8003C210_temp_v1 *) partsBase)->m5FC) = 0x60;
    (((Rec_func_8003C210_temp_v1 *) partsBase)->m5FE) = 0x60;
    (((Rec_func_8003C210_temp_v1 *) partsBase)->m600) = 0x200;
    (((Rec_func_8003C210_temp_v1 *) partsBase)->m5F8) = 0;
    (((Rec_func_8003C210_temp_v1 *) partsBase)->m5FA) = 0;
    (((Rec_func_8003C210_temp_v1 *) partsBase)->m602) = 0x138;
    entityId = (((Rec_func_8003C210_arg0 *) entity)->m8);
    shadowHalfZ = 0x258;
    if ((entityId == 1) || (entityId == 3) || (entityId == 5) || (entityId == 7) || (entityId == 9)) {
        shadowHalfX = 0x1A4;
        shadowHalfZ = 0x208;
        (((Rec_func_8003C210_arg0 *) entity)->m98) = -0x546;
        (((Rec_func_8003C210_arg0 *) entity)->m9A) = 0x15E;
        (((Rec_func_8003C210_arg0 *) entity)->m9E) = 0x546;
        (((Rec_func_8003C210_arg0 *) entity)->m9C) = 0x15E;
        (((Rec_func_8003C210_arg0 *) entity)->m90) = 0x15E;
        (((Rec_func_8003C210_arg0 *) entity)->m92) = 0x15E;
    }
    if ((((Rec_func_8003C210_arg0 *) entity)->m8) == 0xE) {
        parts = (((Rec_func_8003C210_arg0 *) entity)->m198);
        (((Rec_func_8003C210_arg0 *) entity)->m98) = -0x546;
        (((Rec_func_8003C210_arg0 *) entity)->m9A) = 0x15E;
        (((Rec_func_8003C210_arg0 *) entity)->m9E) = 0x546;
        (((Rec_func_8003C210_arg0 *) entity)->m9C) = 0x15E;
        (((Rec_func_8003C210_arg0 *) entity)->m90) = 0x15E;
        (((Rec_func_8003C210_arg0 *) entity)->m92) = 0x15E;
        (((Rec_func_8003C210_temp_s0 *) parts)->mA14) = 0;
        if (checkBitFlag((s32) &D_800D47EC, 0x50U) != 0) {
            (((Rec_func_8003C210_temp_s0 *) parts)->mA14) = 1;
        }
        shadowHalfX = 0x1A4;
        shadowHalfZ = 0x208;
        (((Rec_func_8003C210_temp_s0 *) parts)->mA88) = (void *) (parts + 0x48);
        (((Rec_func_8003C210_temp_s0 *) parts)->mA40) = 0x42;
        (((Rec_func_8003C210_temp_s0 *) parts)->mAA8) = parts;
        (((Rec_func_8003C210_temp_s0 *) parts)->mA44) = -0x28E;
        (((Rec_func_8003C210_temp_s0 *) parts)->mA48) = 0;
        (((Rec_func_8003C210_temp_s0 *) parts)->mA7C) = 0;
        (((Rec_func_8003C210_temp_s0 *) parts)->mA7E) = 0;
        (((Rec_func_8003C210_temp_s0 *) parts)->mA80) = 0;
        (((Rec_func_8003C210_temp_s0 *) parts)->mAAC) = 0;
        (((Rec_func_8003C210_temp_s0 *) parts)->mAAE) = 0;
    }
    if ((((Rec_func_8003C210_arg0 *) entity)->m8) == 0xF) {
        partsAlt = (((Rec_func_8003C210_arg0 *) entity)->m198);
        (((Rec_func_8003C210_arg0 *) entity)->m98) = -0x32A;
        (((Rec_func_8003C210_arg0 *) entity)->m9A) = 0xFA;
        (((Rec_func_8003C210_arg0 *) entity)->m9E) = 0x32A;
        (((Rec_func_8003C210_arg0 *) entity)->m9C) = 0xFA;
        (((Rec_func_8003C210_arg0 *) entity)->m90) = 0xFA;
        (((Rec_func_8003C210_arg0 *) entity)->m92) = 0xFA;
        (((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mA14) = 0;
        (((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mA88) = (void *) (partsAlt + 0x48);
        (((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mA40) = 8;
        (((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mAA8) = partsAlt;
        (((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mA44) = -0x1AD;
        (((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mA48) = 0;
        (((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mA7C) = 0;
        (((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mA7E) = 0;
        (((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mA80) = 0;
        (((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mAAC) = 0;
        (((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mAAE) = 0;
        (((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mA14) = (s32) ((((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mA14) | 0x40);
        if (checkBitFlag((s32) &gCommonFlags, 0xFFU) != 0) {
            (((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mA14) = (s32) ((((Rec_func_8003C210_temp_s0_2 *) partsAlt)->mA14) | 1);
        }
        shadowHalfX = 0x172;
        shadowHalfZ = 0x1CC;
    }
    if (((((Rec_func_8003C210_arg0 *) entity)->m8) == 1) || ((((Rec_func_8003C210_arg0 *) entity)->m8) == 3) || ((((Rec_func_8003C210_arg0 *) entity)->m8) == 5) || ((((Rec_func_8003C210_arg0 *) entity)->m8) == 7) || ((((Rec_func_8003C210_arg0 *) entity)->m8) == 9)) {
        partsTable = (((Rec_func_8003C210_arg0 *) entity)->m198);
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mA40) = -0x28;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mA44) = -0x170;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mAEC) = -0x30;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mAF0) = -0x20;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mB98) = -0x5B;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mB9C) = 0x61;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mC44) = -1;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mC48) = 0x7F;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mA48) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mAAC) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mAAE) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mA7E) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mAF4) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mB58) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mB5A) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mB2A) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mBA0) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mC04) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mC06) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mBD6) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mC4C) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mCB0) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mCB2) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mC82) = 0;
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mA14) = (s32) ((((Rec_func_8003C210_temp_v0 *) partsTable)->mA14) | 0x41);
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mAC0) = (s32) ((((Rec_func_8003C210_temp_v0 *) partsTable)->mAC0) | 0x41);
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mB6C) = (s32) ((((Rec_func_8003C210_temp_v0 *) partsTable)->mB6C) | 0x41);
        (((Rec_func_8003C210_temp_v0 *) partsTable)->mC18) = (s32) ((((Rec_func_8003C210_temp_v0 *) partsTable)->mC18) | 0x41);
    }
    if (!(D_800CE5D2 & 1)) {
        createKageShadow(entity + 0x16C, 0, shadowHalfX | (shadowHalfZ << 0x10), 0, (((Rec_func_8003C210_arg0 *) entity)->m198) + 0x5C);
    }
    if (((((Rec_func_8003C210_arg0 *) entity)->m10E) & 0xFFF) == 0xC) {
        initEnemyAttachedParts(entity);
    }
}
