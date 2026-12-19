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

s32 Check_event_flg();
s32 Texture_Move();
extern char D_800D4A2C[];

void func_8005D314(void *arg0) {
    u16 temp_v1;

    if ((Check_event_flg((s32) &D_800D4A2C, 5U) == 0) && (Check_event_flg((s32) &D_800D4A2C, 0xFU) == 0)) {
        temp_v1 = M2C_FIELD(arg0, u16 *, 0x10E);
        if (temp_v1 & 0x100) {
            M2C_FIELD(arg0, u16 *, 0x10E) = (u16) (temp_v1 & 0xFEFF);
            Texture_Move(M2C_FIELD(arg0, s32 *, 0x198) + 4, M2C_FIELD(arg0, u8 *, 0x104) + 2, 0, M2C_FIELD(arg0, u8 *, 0x105) + 0x1E2);
        }
    }
}
