/* adapted from similar verified C in buildSelectEntryMatrices in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

void normalizeVector(s32, s32 *);              /* extern */
extern u8 gSaveScreenWork[];
extern u8 func_801C382C[];
extern u8 D_801C394C[];

/**
 * Builds the GTE matrices for one select-screen entry: the first row of its light matrix is the
 * normalised offset vector scaled by -entry scale (the light direction), and the diagonal of its
 * colour matrix is the entry's RGB colour scaled by 16.
 */
void buildSelectEntryMatrices(s32 entryIndex, s32 offsetVec, u8 *color) {
    s32 normalized[3];
    s32 matrixOfs;
    u8 *colorMatrix;
    u8 *entry;
    u8 *lightMatrix;

    entry = (entryIndex * 0x10) + gSaveScreenWork;
    matrixOfs = entryIndex << 5;
    lightMatrix = matrixOfs + &func_801C382C[0xFC];
    colorMatrix = matrixOfs + &D_801C394C[0x5C];
    normalizeVector(offsetVec, normalized);
    *(s16 *)(lightMatrix + 0) = (s16)(normalized[0] * -(s32)entry[4]);
    *(s16 *)(lightMatrix + 2) = (s16)(normalized[1] * -(s32)entry[4]);
    *(s16 *)(lightMatrix + 4) = (s16)(normalized[2] * -(s32)entry[4]);
    *(s16 *)(colorMatrix + 0) = (s16)(color[0] * 0x10);
    *(s16 *)(colorMatrix + 6) = (s16)(color[1] * 0x10);
    *(s16 *)(colorMatrix + 0xC) = (s16)(color[2] * 0x10);
}
