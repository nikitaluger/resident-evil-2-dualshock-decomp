/* identical to func_800536C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_80052DF8(void); /* matched callee */
M2C_UNK func_80052E54();                            /* extern */
extern M2C_UNK D_800D7818;

void func_8005369C(void) {
    s32 temp_v0;
    s32 var_s1;
    u32 var_s2;
    void *temp_s0;
    void *temp_v1;
    void *temp_v1_2;

    var_s2 = 0;
    var_s1 = 0;
    do {
        temp_s0 = (void *) ((s8 *) &D_800D7818 + var_s1);
        if (M2C_FIELD(temp_s0, u8 *, 1) != 0) {
loop_2:
            temp_v0 = ((s32 (*)()) *(s32 *)(0x1F800000 + (*M2C_FIELD(temp_s0, u8 **, 0x1C) * 4)))(temp_s0);
            if (temp_v0 == 1) {
                goto loop_2;
            }
            if ((temp_v0 != 2) && (M2C_FIELD((temp_s0 + M2C_FIELD(temp_s0, s8 *, 2)), s8 *, 4) >= 0)) {
                temp_v1 = M2C_FIELD(temp_s0, M2C_UNK **, 0x140);
                M2C_FIELD(temp_s0, M2C_UNK **, 0x140) = (void *) (temp_v1 - 4);
                temp_v1_2 = temp_s0 + M2C_FIELD(temp_s0, s8 *, 2);
                M2C_FIELD(temp_s0, u8 **, 0x1C) = (u8 *) M2C_FIELD(temp_v1, u8 **, -4);
                M2C_FIELD(temp_v1_2, u8 *, 4) = (u8) (M2C_FIELD(temp_v1_2, u8 *, 4) - 1);
                goto loop_2;
            }
        }
        var_s2 += 1;
        var_s1 += 0x174;
    } while (var_s2 < 0xAU);
    func_80052DF8();
    func_80052E54();
}


