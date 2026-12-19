/* identical to func_80035408 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8008D9FC(s32, M2C_UNK *);
M2C_UNK func_8008DB0C(M2C_UNK *, u16 *, s32 *);
M2C_UNK func_8008E1AC(u16 *, M2C_UNK *);

void func_80035424(void *arg0, void *arg1) {
    u16 sp10[3];
    s32 sp18[3];
    s32 sp28[8];
    s32 var_s2;
    s32 *var_s4;
    void *var_s0;
    s32 *pMat;

    do
    {
      var_s2 = M2C_FIELD(arg0, s32 *, 0x1E8);
    }
    while (0);
    var_s4 = arg0 + 0x84;
    if (var_s2 != 0) {
        pMat = sp28;
        var_s0 = arg0 + 0x84 + 8;
        __repair_rows: {
            sp10[1] = M2C_FIELD(arg0, u16 *, 0x76);
            sp10[2] = 0;
            sp10[0] = 0;
            func_8008E1AC(sp10, pMat);
            if (M2C_FIELD(arg0, s32 *, 0) & 0x02000000) {
                func_8008D9FC(M2C_FIELD(arg0, s32 *, 0x80), pMat);
            }
            sp10[0] = M2C_FIELD(var_s0, u16 *, 8);
            sp10[1] = M2C_FIELD(var_s0, u16 *, 0xC);
            sp10[2] = M2C_FIELD(var_s0, u16 *, 0xA);
            func_8008DB0C(pMat, sp10, sp18);
            M2C_FIELD(var_s0, s16 *, 0x14) = (s16) sp18[0];
            M2C_FIELD(var_s0, s16 *, 0x16) = (s16) sp18[2];
            *var_s4 = M2C_FIELD(arg1, s32 *, 0) + sp18[0];
            var_s2 -= 1;
            M2C_FIELD(var_s0, s32 *, -4) = (s32) (M2C_FIELD(arg1, s32 *, 4) + sp18[1]);
            var_s4 += 8;
            M2C_FIELD(var_s0, s32 *, 0) = (s32) (M2C_FIELD(arg1, s32 *, 8) + sp18[2]);
            var_s0 += 0x20;
        }
if (var_s2 != 0) { do { goto __repair_rows; } while (0); }
    }
}
