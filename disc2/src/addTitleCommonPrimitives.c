/** Adds the two common title-screen sprite primitives (background and frame) to the GPU ordering table for the current draw buffer. */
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

extern s32 g_titleOtBase[];
extern s32 g_titlePrimData[];
extern u8 gDrawBufferId;
void addPrimitive(s32, s32);

void addTitleCommonPrimitives(void) {
    s32 *otBase;
    s32 *primBase;
    s32 m1;
    s32 m2;

    otBase = g_titleOtBase;
    primBase = g_titlePrimData;
    m1 = gDrawBufferId * 0x14 + 0x600;
    addPrimitive(otBase[0] + 4, primBase[0] + m1);
    m2 = gDrawBufferId * 0xC + 0x628;
    addPrimitive(otBase[0] + 4, primBase[0] + m2);
}
