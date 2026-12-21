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

extern s32 gStopFlags[];
s32 mojiSetMessage(s32 arg0, u32 arg1, u32 arg2, u32 arg3);

/**
 * Message opcode: reads a six-byte message command (message number, attribute
 * byte and a 16-bit stop value), advances the script pointer and hands the
 * message to mojiSetMessage. The stop value is also raised in gStopFlags so the
 * message can halt script execution. Returns 1 to keep dispatching.
 */
s32 execSceMessage(SceCmdStream *pSce) {
    u8 messNo;
    u8 attr;
    u16 stopHi;
    u8 *pData;

    pData = pSce->Data;
    messNo = pData[2];
    attr = pData[3];
    stopHi = *(u16 *)(pData + 4);
    pSce->Data = pData + 6;
    mojiSetMessage(0, attr | 0x300, (u32)messNo, (u32)stopHi << 0x10);
    gStopFlags[0] |= (u32)stopHi << 0x10;
    return 1;
}
