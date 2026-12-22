/* identical to func_80089AB4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Clears one 0x18-byte CD command queue entry: zeroes the first word, the command bytes at +4..+8 and
 * the three words at +0xC, +0x10 and +0x14. The queue (dsCmdQueue) has 8 such entries and this runs on
 * each of them when it is initialised or reset.
 */
void clearCdCmdEntry(void *cmdEntry) {
    s32 remaining;
    void *clearPtr;

    remaining = 3;
    clearPtr = cmdEntry + 3;
    M2C_FIELD(cmdEntry, s32 *, 0) = 0;
    M2C_FIELD(cmdEntry, s8 *, 4) = 0;
    do {
        M2C_FIELD(clearPtr, s8 *, 5) = 0;
        remaining -= 1;
        clearPtr -= 1;
    } while (remaining >= 0);
    M2C_FIELD(cmdEntry, s32 *, 0xC) = 0;
    M2C_FIELD(cmdEntry, s32 *, 0x10) = 0;
    M2C_FIELD(cmdEntry, s32 *, 0x14) = 0;
}
