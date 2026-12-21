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

M2C_UNK padVibFadeSet(u16, u8, u8, u16);            /* extern */

typedef struct {
    char pad0[0x1C];
    void *m1C;
} Rec_func_800593E4_arg0;
typedef struct {
    char pad0[0x2];
    u8 m2;
    u8 m3;
    u16 m4;
    u16 m6;
} Rec_func_800593E4_temp_v0;

/**
 * Scene opcode handler: decodes an 8-byte pad vibration-fade command (duration at +4, start and end
 * levels at +2/+3, mode at +6), starts the fade with padVibFadeSet, and advances the command stream.
 */
s32 sceExecVibFadeCommand(void *pSce) {
    void *pCmd;

    pCmd = (((Rec_func_800593E4_arg0 *) pSce)->m1C);
    padVibFadeSet((((Rec_func_800593E4_temp_v0 *) pCmd)->m4), (((Rec_func_800593E4_temp_v0 *) pCmd)->m2), (((Rec_func_800593E4_temp_v0 *) pCmd)->m3), (((Rec_func_800593E4_temp_v0 *) pCmd)->m6));
    (((Rec_func_800593E4_arg0 *) pSce)->m1C) = (void *) ((((Rec_func_800593E4_arg0 *) pSce)->m1C) + 8);
    return 1;
}
