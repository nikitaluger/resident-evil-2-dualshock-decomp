/* identical to func_80095330 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 2) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_80095434(s32);                         /* extern */
M2C_UNK func_8009553C();                            /* extern */
M2C_UNK func_800955F4();                            /* extern */
M2C_UNK func_800957A4();                            /* extern */
M2C_UNK func_800957B4();                            /* extern */
M2C_UNK changeClearPad(M2C_UNK);                     /* extern */

void func_80095378(s32 arg0) {
    changeClearPad(0);
    func_800957A4();
    func_80095434(arg0);
    func_8009553C();
    func_800955F4();
    func_800957B4();
}
