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

void mem_cpy(u8 *, u8 *, s32); /* matched callee */
extern void *gRodemWorkBuf;

/**
 * Scrolls the RODEM terminal message buffer up by one text row and clears the last row with spaces.
 */
void scrollRodemMessageBuffer(void) {
    s32 dstChar;
    s32 srcChar;
    s32 dstAttr;
    s32 srcAttr;
    u32 i;
    void *workBuf;
    void *unused;

    workBuf = gRodemWorkBuf;
    i = 0;
    srcAttr = 0x18A;
    dstAttr = 0x16C;
    srcChar = 0x22;
    dstChar = 4;
    do {
        mem_cpy(workBuf + dstChar, workBuf + srcChar, 0x1E);
        mem_cpy(workBuf + dstAttr, workBuf + srcAttr, 0x1E);
        srcAttr += 0x1E;
        dstAttr += 0x1E;
        srcChar += 0x1E;
        i += 1;
        dstChar += 0x1E;
    } while (i < 0xBU);
    i = 0;
    do {
        M2C_FIELD(workBuf + i, s8 *, 0x14E) = 0x20;
        M2C_FIELD(workBuf + i, s8 *, 0x2B6) = 0;
        i += 1;
    } while (i < 0x1EU);
}




