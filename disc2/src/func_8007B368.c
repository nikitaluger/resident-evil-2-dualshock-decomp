/* identical to func_8007B3B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_800812E0(void); /* matched callee */
void func_80081EB4(void); /* matched callee */
s32 func_8007C5F0(s16, s16);                        /* extern */
extern M2C_UNK D_800EA208;

void func_8007B368(s16 arg0, s16 arg1) {
    u8 temp_v1;
    void *temp_s0;

    temp_s0 = *(&D_800EA208 + arg0) + (arg1 * 0xB0);
    func_800812E0();
    func_80081EB4();
    temp_v1 = M2C_FIELD(temp_s0, u8 *, 0x17);
    M2C_FIELD((temp_v1 + temp_s0), u8 *, 0x37) = temp_v1;
    M2C_FIELD(temp_s0, s8 *, 0x18) = 0;
    M2C_FIELD(temp_s0, s8 *, 0x19) = 0;
    M2C_FIELD(((M2C_FIELD(temp_s0, u8 *, 0x17) * 2) + temp_s0), s16 *, 0x60) = 0x7F;
    M2C_FIELD((temp_s0 + M2C_FIELD(temp_s0, u8 *, 0x17)), s8 *, 0x27) = 0x40;
    M2C_FIELD(temp_s0, s32 *, 0x90) = func_8007C5F0(arg0, arg1);
}
