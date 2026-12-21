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

extern SceAotEntry *Sce_aot[];
extern SceAotEntry *pCAot;
extern void (*Sce_at_jump_tbl[])(void *);

/**
 * Runs the AOT trigger named by the current scene command: command byte 1
 * selects the trigger slot, the entry's Id selects a handler from
 * Sce_at_jump_tbl and the handler receives the entry payload - Data at 0xC, or
 * the four-point payload at 0x14 when Type has bit 0x80. The command pointer
 * then advances by two bytes. Returns 1.
 */
s32 aotOn(SceCmdStream *pSce) {
    u8 *pArg;
    SceAotEntry *pAot;

    pAot = Sce_aot[pSce->Data[1]];
    pCAot = pAot;
    pArg = (u8 *)pAot + 0x14;
    if ((pAot->Type & 0x80) == 0) {
        pArg = (u8 *)pAot + 0xC;
    }
    Sce_at_jump_tbl[pAot->Id](pArg);
    /* One register is reused for the command cursor in the target, so keep
       pAot as the cursor here: load, step two bytes, store back. */
    pAot = (SceAotEntry *)pSce->Data; pAot = (SceAotEntry *)((u8 *)pAot + 2); pSce->Data = (u8 *)pAot;
    return 1;
}
