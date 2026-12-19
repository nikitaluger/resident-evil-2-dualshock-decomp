/* identical to func_80035530 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80034D28();
s32 func_80035424();
extern s32 D_800CE2EC;
extern s32 *D_800CFDCC;

void func_8003554C(void *arg0) {
    s32 **var_s0;
    s32 *temp_a0;

    func_80035424(arg0, arg0 + 0x38);
    M2C_FIELD(arg0, u8 *, 0xD) = 0xFF;
    var_s0 = &D_800CFDCC;
    if (D_800CE2EC != &D_800CFDCC) {
        do {
            temp_a0 = *var_s0;
            if ((arg0 != temp_a0) && (*temp_a0 & 1)) {
                func_80034D28(temp_a0, arg0);
            }
            var_s0++;
        } while (var_s0 != D_800CE2EC);
    }
}


