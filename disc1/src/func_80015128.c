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

void setFlagBit(s32, u32); /* matched callee */
s32 Check_event_flg(s32, u32); /* matched callee */
M2C_UNK func_8005B9F4(s32);                         /* extern */
extern M2C_UNK Common_flg;
extern M2C_UNK D_800D48BC;

void func_80015128(void) {
    u32 var_s0;
    u32 var_s0_2;
    u32 var_s0_3;
    u32 var_s0_4;
    u32 var_s1;

    var_s1 = 0;
    if (Check_event_flg((s32) &Common_flg, 0xFCU) == 0) {
        var_s0 = 0xF8;
        do {
            if (Check_event_flg((s32) &D_800D48BC, var_s0) != 0) {
                var_s1 += 1;
            }
            var_s0 += 1;
        } while (var_s0 < 0x100U);
        if (var_s1 >= 7U) {
            setFlagBit((s32) &Common_flg, 0xFCU);
            func_8005B9F4(0x0105FF34);
            var_s0_2 = 7;
            do {
                if (var_s0_2 == 0xF) {
                    var_s0_2 = 0x10;
                }
                func_8005B9F4((var_s0_2 << 0x10) | 0x0100FF34);
                var_s0_2 += 1;
            } while (var_s0_2 < 0x18U);
            var_s0_3 = 0;
            do {
                if (var_s0_3 == 8) {
                    var_s0_3 = 9;
                }
                if (var_s0_3 == 0x17) {
                    var_s0_3 = 0x19;
                }
                func_8005B9F4((var_s0_3 << 0x10) | 0x0200FF34);
                var_s0_3 += 1;
            } while (var_s0_3 < 0x1CU);
            var_s0_4 = 0;
            do {
                if (var_s0_4 == 5) {
                    var_s0_4 = 7;
                }
                func_8005B9F4((var_s0_4 << 0x10) | 0x0300FF34);
                var_s0_4 += 1;
            } while (var_s0_4 < 0xCU);
        }
    }
}


