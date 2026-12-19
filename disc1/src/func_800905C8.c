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

M2C_UNK func_8009040C(M2C_UNK *, s32);              /* extern */
extern M2C_UNK D_800125B4;
extern void *pGpuJumpTable;

void func_800905C8(s32 arg0, u8 arg1, s32 arg2, s32 arg3) {
    func_8009040C(&D_800125B4, arg0);
    M2C_FIELD(pGpuJumpTable, M2C_UNK (**)(s32, s32, M2C_UNK, s32), 8)(M2C_FIELD(pGpuJumpTable, s32 *, 0xC), arg0, 8, (((arg3 & 0xFF) << 0x10) | 0x80000000) | ((arg2 & 0xFF) << 8) | (arg1 & 0xFF));
}
