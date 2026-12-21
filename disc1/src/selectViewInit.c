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

extern s32 func_801C3B70;
extern M2C_UNK checkMemoryCardFormat;

/**
 * Select_view_init (SELECT.C): initialises the 3D view used by the Extreme Battle character-select
 * screen, storing the view translation, viewpoint and rotation parameters. The
 * checkMemoryCardFormat-based addresses are cross-overlay symbol aliases for this overlay's view data,
 * not the memory-card code.
 */
void selectViewInit(void) {
    M2C_FIELD(&checkMemoryCardFormat, s32 *, 0x1C) = 0x1446;
    func_801C3B70 = -0x960;
    M2C_FIELD(&checkMemoryCardFormat, s32 *, 0x24) = 0x30C;
    M2C_FIELD(&checkMemoryCardFormat, s32 *, 0x30) = -0x7D0;
    M2C_FIELD(&checkMemoryCardFormat, s32 *, 0x18) = 0;
    M2C_FIELD(&checkMemoryCardFormat, s32 *, 0x2C) = 0;
    M2C_FIELD(&checkMemoryCardFormat, s32 *, 0x34) = 0x82;
}
