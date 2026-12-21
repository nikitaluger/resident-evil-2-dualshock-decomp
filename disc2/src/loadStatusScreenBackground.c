/* identical to loadStatusScreenBackground in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK prepareSpritePrimitive(M2C_UNK);                     /* extern */
M2C_UNK setupGpuPrimitive(s16 *, M2C_UNK);              /* extern */
M2C_UNK func_80090680(s16 *, M2C_UNK);              /* extern */

void loadStatusScreenBackground(s32 arg0) {
    s16 sp10[4];

    sp10[0] = 0x1C0;
    sp10[1] = 0x100;
    sp10[2] = 0x40;
    sp10[3] = 0x100;
    if (arg0 != 0) {
        setupGpuPrimitive(sp10, 0x801B5000);
    } else {
        func_80090680(sp10, 0x801B5000);
    }
    prepareSpritePrimitive(0);
}
