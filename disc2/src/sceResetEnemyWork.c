/* identical to func_80056F9C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/**
 * SCE script command that resets the current actor's work state: sets routine 0 to 1, clears the
 * part-kind field for low actor ids, clears part-state bits 12/14 and a flag byte, then advances the
 * bytecode stream by one. Returns 1 to keep the task running.
 */
s32 sceResetEnemyWork(void *pTask) {
    void *pWork;

    pWork = M2C_FIELD(pTask, M2C_UNK **, 0x154);
    M2C_FIELD(pWork, s32 *, 4) = 1;
    if ((u8) M2C_FIELD(pWork, u8 *, 8) < 0x10U) {
        M2C_FIELD(pWork, u16 *, 0x10E) = (u16) (M2C_FIELD(pWork, u16 *, 0x10E) & 0xFFF);
    }
    M2C_FIELD(pWork, s8 *, 0x1C0) = 0;
    M2C_FIELD(pWork, u16 *, 0x10E) = (u16) (M2C_FIELD(pWork, u16 *, 0x10E) & 0xAFFF);
    M2C_FIELD(pTask, s32 *, 0x1C) = (s32) (M2C_FIELD(pTask, s32 *, 0x1C) + 1);
    return 1;
}
