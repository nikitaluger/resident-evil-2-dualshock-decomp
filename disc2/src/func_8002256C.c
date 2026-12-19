/* identical to func_8002256C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80015FE8();                             /* extern */
s32 func_8001CBE8(M2C_UNK, s16, void *, u16 *);     /* extern */
extern M2C_UNK D_800D8CA8;
extern void *D_800DCB88;
extern s8 D_800DF301;

void func_8002256C(void) {
    u16 sp10[3];
    char __repair_stack_padding[10];
    s16 var_v1;
    s32 temp_ret;
    s32 var_s0;
    u32 temp_v1;
    void *temp_s1;

    D_800DF301 = 1;
    sp10[0] = M2C_FIELD(D_800DCB88, u16 *, 0x2C);
    sp10[1] = M2C_FIELD(D_800DCB88, u16 *, 0x2E);
    var_s0 = 0x13;
    sp10[2] = M2C_FIELD(D_800DCB88, u16 *, 0x30);
    do
    {
        var_s0 -= 1;
        temp_v1 = func_8001CBE8(0x06042000, M2C_FIELD(D_800DCB88, s16 *, 0x22), D_800DCB88 + 0x4C, sp10) & 0xFF;
        if (temp_v1 < 0xFFU)
        {
            temp_s1 = (void *)((u8 *)&D_800D8CA8 + (temp_v1 * 0x7C));
            temp_ret = func_80015FE8();
            M2C_FIELD(temp_s1, s16 *, 0x46) = (s16) (((temp_ret % 50) * 0x28) - 0x3E8);
            if (func_80015FE8() & 2)
            {
                var_v1 = 0x400;
            }
            else
            {
              var_v1 = 0xC00;
            }
            M2C_FIELD(temp_s1, s16 *, 0x48) = var_v1;
        }
        else
        {
            var_s0 = 0;
        }
        sp10[1] += 0x1B0;
    } while (var_s0 != 0);
    {
        void *p = D_800DCB88;
        M2C_FIELD(p, s8 *, 1) = 0;
        M2C_FIELD(p, s8 *, 0) = 0;
        M2C_FIELD(p, s16 *, 0x18) = 0;
    }
}
