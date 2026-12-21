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

M2C_UNK setSpecialItemCodeEntry(s32);                         /* extern */

typedef struct {
    char pad0[0x1C];
    void *cmdPtr;
} Rec_func_80057E98_arg0;
typedef struct {
    char pad0[0x2];
    u16 cmd;
    u16 arg1;
    u16 arg2;
} Rec_func_80057E98_temp_v0;

/* SCE command entry executor: reads u16 command fields from the command buffer entry at +0x1C,
 * packs them into a code for setSpecialItemCodeEntry, then advances the buffer pointer by 8 bytes. */
s32 sceExecCommandEntry(void *entry) {
    Rec_func_80057E98_temp_v0 *cmd;

    cmd = ((Rec_func_80057E98_arg0 *) entry)->cmdPtr;
    setSpecialItemCodeEntry((cmd->cmd << 0x10) | cmd->arg1 | cmd->arg2);
    ((Rec_func_80057E98_arg0 *) entry)->cmdPtr += 8;
    return 1;
}
