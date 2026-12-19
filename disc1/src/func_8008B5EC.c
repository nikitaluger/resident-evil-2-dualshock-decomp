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

M2C_UNK handleCdCommand(s32, u8 *);                   /* extern */
M2C_UNK cdCommandSequence(s32, u8 *);                   /* extern */
M2C_UNK func_8008BA60(s32, u8 *);                   /* extern */
M2C_UNK func_8008BC3C(u8 *);                        /* extern */
extern u8 cdStatus;
extern s32 cdControlState;
extern s32 D_800AD260;
extern M2C_UNK D_800AD280;

void func_8008B5EC(s32 arg0, u8 *arg1) {
    s32 temp_a0;
    s32 var_s0;

    var_s0 = arg0;
    if ((*(&D_800AD280 + cdStatus) != 0) || ((var_s0 & 0xFF) == 5)) {
        func_8008BC3C(arg1);
    }
    D_800AD260 = 0;
    if (*arg1 & 0x10) {
        var_s0 = 5;
    }
    switch (cdControlState) {
    case 0x1F:
        handleCdCommand(var_s0 & 0xFF, arg1);
        break;
    case 0x20:
        cdCommandSequence(var_s0 & 0xFF, arg1);
        break;
    default:
        func_8008BA60(var_s0 & 0xFF, arg1);
        break;
    }
    if (D_800AD260 == 0) {
        cdControlState = 0x21;
    }
}
