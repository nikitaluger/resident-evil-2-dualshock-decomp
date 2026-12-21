/* identical to func_8005D314 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 checkBitFlag();
s32 textureMoveAll();
extern char D_800D49E4[];

/**
 * When the object's texture-move flag (0x100) is set and the required global bitflags are clear,
 * clears the flag and applies textureMoveAll to the object's model data.
 */
void updateObjectTextureMove(void *obj) {
    u16 flags;

    if ((checkBitFlag((s32) &D_800D49E4, 5U) == 0) && (checkBitFlag((s32) &D_800D49E4, 0xFU) == 0)) {
        flags = M2C_FIELD(obj, u16 *, 0x10E);
        if (flags & 0x100) {
            M2C_FIELD(obj, u16 *, 0x10E) = (u16) (flags & 0xFEFF);
            textureMoveAll(M2C_FIELD(obj, s32 *, 0x198) + 4, M2C_FIELD(obj, u8 *, 0x104) + 2, 0, M2C_FIELD(obj, u8 *, 0x105) + 0x1E2);
        }
    }
}
