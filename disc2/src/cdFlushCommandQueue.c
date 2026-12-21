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

void enableCdCommand(void); /* matched callee */
M2C_UNK resetCdCommand();                            /* extern */
M2C_UNK func_8008C890(M2C_UNK *, s32);              /* extern */
extern M2C_UNK dsCmdQueue;
extern s32 dsCmdHead;
extern s32 dsCmdIndex;
extern s32 dsCmdCount;

/* Resets the CD command ring: zeroes all 8 entries of 0x18 bytes, the head/index/count, re-issues the pending sync command via func_8008C890, and re-enables the CD command queue. */ void cdFlushCommandQueue(void) {
    M2C_UNK *entry;
    s32 count;
    s32 i;
    void *pos;

    resetCdCommand();
    count = 0;
    entry = &dsCmdQueue;
    dsCmdCount = 0;
    dsCmdIndex = 0;
    dsCmdHead = 0;
    do {
        i = 3;
        pos = (s8 *) entry + 3;
        M2C_FIELD(entry, s32 *, 0) = 0;
        M2C_FIELD(entry, s8 *, 4) = 0;
loop_2:
        M2C_FIELD(pos, s8 *, 5) = 0;
        i -= 1;
        pos -= 1;
        if (i >= 0) {
            goto loop_2;
        }
        M2C_FIELD(entry, s32 *, 0xC) = 0;
        M2C_FIELD(entry, s32 *, 0x10) = 0;
        M2C_FIELD(entry, s32 *, 0x14) = 0;
        count += 1;
        entry += 6;
    } while (count < 8);
    func_8008C890(entry, count);
    enableCdCommand();
}
