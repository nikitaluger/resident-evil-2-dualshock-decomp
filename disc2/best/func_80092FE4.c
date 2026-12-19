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

s32 func_80093548();
extern s32 D_800C401C;
extern s32 D_800C4020;
extern s32 D_800C4024;

void *func_80092FE4(void *arg0) {
    s32 temp_v0;
    void *var_v0;

    temp_v0 = func_80093548(D_800C4024, arg0);
    var_v0 = NULL;
    if (temp_v0 >= 0) {
        M2C_FIELD(arg0, s32 *, 0x60) = (s32) D_800C401C;
        M2C_FIELD(arg0, s32 *, 0x64) = (s32) D_800C4020;
        M2C_FIELD(arg0, u16 *, 0x40) = (u16) *(u16 *)((M2C_FIELD(arg0, u16 *, 0x70) * 8) + D_800C4020);
        M2C_FIELD(arg0, u16 *, 0x42) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x70) * 8) + D_800C4020), u16 *, 2);
        M2C_FIELD(arg0, u16 *, 0x44) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x70) * 8) + D_800C4020), u16 *, 4);
        M2C_FIELD(arg0, u16 *, 0x48) = (u16) *(u16 *)((M2C_FIELD(arg0, u16 *, 0x72) * 8) + D_800C4020);
        M2C_FIELD(arg0, u16 *, 0x4A) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x72) * 8) + D_800C4020), u16 *, 2);
        M2C_FIELD(arg0, u16 *, 0x4C) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x72) * 8) + D_800C4020), u16 *, 4);
        M2C_FIELD(arg0, u16 *, 0x50) = (u16) *(u16 *)((M2C_FIELD(arg0, u16 *, 0x74) * 8) + D_800C4020);
        M2C_FIELD(arg0, u16 *, 0x52) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x74) * 8) + D_800C4020), u16 *, 2);
        M2C_FIELD(arg0, u16 *, 0x54) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x74) * 8) + D_800C4020), u16 *, 4);
        D_800C4024 += temp_v0;
        M2C_FIELD(arg0, u16 *, 0x58) = (u16) *(u16 *)((M2C_FIELD(arg0, u16 *, 0x76) * 8) + D_800C4020);
        M2C_FIELD(arg0, u16 *, 0x5A) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x76) * 8) + D_800C4020), u16 *, 2);
        M2C_FIELD(arg0, u16 *, 0x5C) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x76) * 8) + D_800C4020), u16 *, 4);
        M2C_FIELD(arg0, u16 *, 0x20) = (u16) *(u16 *)((M2C_FIELD(arg0, u16 *, 0x68) * 8) + D_800C401C);
        M2C_FIELD(arg0, u16 *, 0x22) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x68) * 8) + D_800C401C), u16 *, 2);
        M2C_FIELD(arg0, u16 *, 0x24) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x68) * 8) + D_800C401C), u16 *, 4);
        M2C_FIELD(arg0, u16 *, 0x28) = (u16) *(u16 *)((M2C_FIELD(arg0, u16 *, 0x6A) * 8) + D_800C401C);
        M2C_FIELD(arg0, u16 *, 0x2A) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x6A) * 8) + D_800C401C), u16 *, 2);
        M2C_FIELD(arg0, u16 *, 0x2C) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x6A) * 8) + D_800C401C), u16 *, 4);
        M2C_FIELD(arg0, u16 *, 0x30) = (u16) *(u16 *)((M2C_FIELD(arg0, u16 *, 0x6C) * 8) + D_800C401C);
        M2C_FIELD(arg0, u16 *, 0x32) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x6C) * 8) + D_800C401C), u16 *, 2);
        M2C_FIELD(arg0, u16 *, 0x34) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x6C) * 8) + D_800C401C), u16 *, 4);
        M2C_FIELD(arg0, u16 *, 0x38) = (u16) *(u16 *)((M2C_FIELD(arg0, u16 *, 0x6E) * 8) + D_800C401C);
        M2C_FIELD(arg0, u16 *, 0x3A) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x6E) * 8) + D_800C401C), u16 *, 2);
        var_v0 = arg0;
        M2C_FIELD(var_v0, u16 *, 0x3C) = (u16) M2C_FIELD(((M2C_FIELD(arg0, u16 *, 0x6E) * 8) + D_800C401C), u16 *, 4);
    }
    return var_v0;
}
