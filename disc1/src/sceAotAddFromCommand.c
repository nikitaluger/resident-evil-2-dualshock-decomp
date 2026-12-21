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

/* Scene script task holding the current AOT command stream cursor at 0x1C. */
typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ u8 *pCmd;
} SceAotCmdTask;

/** Adds one AOT entry from the scene command stream: cmd[1] is the AOT slot
 *  number, the slot in Sce_aot gets a pointer to the command payload
 *  (cmd + 2), and the cursor advances by the 0x14-byte command size.
 *  nSceAot counts the slots that were occupied for the first time.
 *  Returns 1 to tell the caller the command was consumed. */
s32 sceAotAddFromCommand(SceAotCmdTask *task) {
    void **slot;

    slot = (void **)((task->pCmd[1] * 4) + (s8 *)&Sce_aot);
    if (*slot == NULL) {
        nSceAot += 1;
    }
    *slot = task->pCmd + 2;
    task->pCmd = task->pCmd + 0x14;
    return 1;
}
