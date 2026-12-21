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

extern M2C_UNK Sce_aot;
extern u8 nSceAot;

/* View of one scene command that carries an AOT entry: the entry payload starts
 * two bytes in, and the flag byte at command offset 3 is 0x80 for the
 * four-point form. */
typedef struct {
    u8 pad0[3];
    u8 flags;
} SceAotCommand;

/* Activates the AOT entry carried by the current scene command: stores a
 * pointer to the entry in the Sce_aot slot named by command byte 1, counts it
 * when that slot was empty, sets the entry's four-point flag and advances the
 * command cursor past the command. Always returns 1. */
s32 sceAotSet(SceCmdStream *cmd) {
    void **aotSlot;
    void *aot;

    aotSlot = (void **) ((M2C_FIELD(cmd->Data, u8 *, 1) * 4) + (s8 *) &Sce_aot);
    if (*aotSlot == NULL) {
        nSceAot += 1;
    }
    *aotSlot = cmd->Data + 2;
    aot = cmd->Data;
    ((SceAotCommand *) aot)->flags = (u8) (((SceAotCommand *) aot)->flags | 0x80);
    cmd->Data = cmd->Data + 0x1C;
    return 1;
}
