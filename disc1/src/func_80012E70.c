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

s32 func_8008AC04(void); /* matched callee */
s32 dsCQEnqueue(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern u8 D_8009A428;
extern s8 D_800D5301;
extern u32 D_800D5324;
extern u32 D_800D5328;
extern u8 D_800D5335;
extern u8 D_800D5337;

void func_80012E70(void) {
    u8 temp_v0;
    u8 temp_v0_2;

    if (func_8008AC04() == 1) {
        temp_v0 = D_8009A428 ^ 1;
        D_8009A428 = temp_v0;
        if (temp_v0 != 0) {
            do {

            } while (dsCQEnqueue(0x11, 0, 0, -1) == 0);
        }
        if (D_800D5337 == 0) {
            D_800D5301 = 3;
        }
    }
    if ((u32) D_800D5328 < (u32) D_800D5324) {
        D_800D5301 = 3;
    }
    temp_v0_2 = D_800D5335 + 1;
    D_800D5335 = temp_v0_2;
    if ((u32) (temp_v0_2 & 0xFF) >= 0x3DU) {
        D_800D5301 = 3;
    }
}
