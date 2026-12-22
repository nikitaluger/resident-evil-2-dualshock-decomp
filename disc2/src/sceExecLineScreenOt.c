/* identical to sceExecLineScreenOt in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched) */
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

M2C_UNK attachLinePacket(u8, u16);                     /* extern */

/* SCE script task: the 0x1C field is the cursor into the command stream. */
typedef struct {
    char pad0[0x1C];
    u8 *Data;
} SceTask;

/* One 4-byte line-screen command: opcode, OT number and OT priority. */
typedef struct {
    u8 cmd;
    u8 otNo;
    u16 prio;
} SceLineScreenOtCmd;

/**
 * SCE line-screen OT command: reads the next 4-byte command from the task's
 * script stream, links the line-screen primitive into the ordering-table slot
 * selected by its OT number and priority, then advances the stream cursor by 4.
 * Returns 1 so the script engine keeps running.
 */
s32 sceExecLineScreenOt(SceTask *pSce) {
    SceLineScreenOtCmd *pCmd;

    pCmd = (SceLineScreenOtCmd *) pSce->Data;
    attachLinePacket(pCmd->otNo, pCmd->prio);
    pSce->Data += 4;
    return 1;
}
