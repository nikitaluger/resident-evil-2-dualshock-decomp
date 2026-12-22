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

M2C_UNK setSoundTableEntry(s32);                         /* extern */

typedef struct {
    char pad0[0x1C];
    void *m1C;
} Rec_func_80057E98_arg0;
typedef struct {
    char pad0[0x2];
    u16 m2;
    u16 m4;
    u16 m6;
} Rec_func_80057E98_temp_v0;

/**
 * SCE command: reads a packed sound-table code from the command stream and stores it via
 * setSoundTableEntry, then advances the stream by 8 bytes.
 */
s32 sceExecSetSoundTable(void *task) {
    void *cmd;

    cmd = (((Rec_func_80057E98_arg0 *) task)->m1C);
    setSoundTableEntry(((((Rec_func_80057E98_temp_v0 *) cmd)->m2) << 0x10) | (((Rec_func_80057E98_temp_v0 *) cmd)->m4) | (((Rec_func_80057E98_temp_v0 *) cmd)->m6));
    (((Rec_func_80057E98_arg0 *) task)->m1C) = (void *) ((((Rec_func_80057E98_arg0 *) task)->m1C) + 8);
    return 1;
}
