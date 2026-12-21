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

typedef struct {
    char pad0[0x90];
    s16 rotX;        /* 0x90 */
    s16 rotY;        /* 0x92 */
    char pad94[0x4];
    s16 posX;        /* 0x98 */
    s16 unk9A;       /* 0x9A */
    s16 unk9C;       /* 0x9C */
    s16 unk9E;       /* 0x9E */
    char padA0[0xF8];
    void *motion;    /* 0x198 */
} SelectWork;
typedef struct {
    char pad0[0xA14];
    s32 flags;       /* 0xA14 */
    char padA18[0x28];
    s32 posX;        /* 0xA40 */
    s32 posY;        /* 0xA44 */
    s32 posZ;        /* 0xA48 */
    char padA4C[0x32];
    s16 unkA7E;      /* 0xA7E */
    char padA80[0x2C];
    s16 unkAAE;      /* 0xAAE */
    s16 unkAAC;      /* 0xAAC */
    char padAB0[0x10];
    s32 unkAC0;      /* 0xAC0 */
    char padAC4[0x28];
    s32 unkAEC;      /* 0xAEC */
    s32 unkAF0;      /* 0xAF0 */
    s32 unkAF4;      /* 0xAF4 */
    char padAF8[0x32];
    s16 unkB5A;      /* 0xB5A */
    char padB2C[0x2C];
    s16 unkB2A;      /* 0xB2A */
    s16 unkB58;      /* 0xB58 */
    char padB5C[0x10];
    s32 unkB6C;      /* 0xB6C */
    char padB70[0x28];
    s32 unkB98;      /* 0xB98 */
    s32 unkB9C;      /* 0xB9C */
    s32 unkBA0;      /* 0xBA0 */
    char padBA4[0x32];
    s16 unkBD6;      /* 0xBD6 */
    char padBD8[0x2C];
    s16 unkC06;      /* 0xC06 */
    s16 unkC04;      /* 0xC04 */
    char padC08[0x10];
    s32 unkC18;      /* 0xC18 */
    char padC1C[0x28];
    s32 unkC44;      /* 0xC44 */
    s32 unkC48;      /* 0xC48 */
    s32 unkC4C;      /* 0xC4C */
    char padC50[0x32];
    s16 unkC82;      /* 0xC82 */
    char padC84[0x2C];
    s16 unkCB0;      /* 0xCB0 */
    s16 unkCB2;      /* 0xCB2 */
    char padCB4[0x10];
    s32 unkCC4;      /* 0xCC4 */
    char padCC8[0x28];
    s32 unkCF0;      /* 0xCF0 */
    s32 unkCF4;      /* 0xCF4 */
    s32 unkCF8;      /* 0xCF8 */
    char padCFC[0x3C];
    void *unkD38;    /* 0xD38 */
    char padD3C[0xE];
    s16 unkD4A;      /* 0xD4A */
    char padD4C[0xC];
    void *unkD58;    /* 0xD58 */
} SelectMotion;

/**
 * Initializes a select-screen motion entry: clears rotation/position fields on
 * the work struct, then zeroes and configures the motion work block it points
 * at (position, flags, bounds, and back-pointers).
 */
void initSelectMotionWork(SelectWork *work) {
    SelectMotion *motion;

    work->unk9A = 0x15E;
    work->unk9C = 0x15E;
    work->rotX = 0x15E;
    motion = work->motion;
    work->posX = -0x546;
    work->rotY = 0x15E;
    work->unk9E = 0x546;
    motion->posX = -0x28;
    motion->posY = -0x170;
    motion->unkAEC = -0x30;
    motion->unkAF0 = -0x20;
    motion->unkB98 = -0x5B;
    motion->posZ = 0;
    motion->unkAAE = 0;
    motion->unkAAC = 0;
    motion->unkA7E = 0;
    motion->unkAF4 = 0;
    motion->unkB2A = 0;
    motion->unkB58 = 0;
    motion->unkB5A = 0;
    motion->unkB9C = 0x61;
    motion->unkBA0 = 0;
    motion->unkC06 = 0;
    motion->unkC04 = 0;
    motion->unkBD6 = 0;
    motion->unkC44 = -1;
    motion->unkC48 = 0x7F;
    motion->flags = (s32)(motion->flags | 0x41);
    motion->unkAC0 = (s32)(motion->unkAC0 | 0x41);
    motion->unkB6C = (s32)(motion->unkB6C | 0x41);
    motion->unkC4C = 0;
    motion->unkCB0 = 0;
    motion->unkCB2 = 0;
    motion->unkC82 = 0;
    motion->unkCC4 = 1;
    motion->unkC18 = (s32)(motion->unkC18 | 0x41);
    motion->unkD38 = (void *)((s32)work->motion + 0x7AC);
    motion->unkD58 = (void *)((s32)work->motion + 0x2C);
    motion->unkCF0 = 0x40;
    motion->unkCF8 = 0;
    motion->unkCF4 = 0x3C0;
    motion->unkD4A = 0xFF;
}
