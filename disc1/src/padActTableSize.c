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

/* Partial view of the pad port work area used to size the act/comb table:
 * id count at 0xE3, actuator count at 0xE9 and the data bytes received so far
 * at 0xEC (same layout as PadConfigPort in padReceiveActData). */
typedef struct PadActSizePort {
    /* 0x00 */ u8 pad_0[0xE3];
    /* 0xE3 */ u8 idCount;
    /* 0xE4 */ u8 pad_E4[5];
    /* 0xE9 */ u8 actCount;
    /* 0xEA */ u8 pad_EA[2];
    /* 0xEC */ s32 dataLength;
} PadActSizePort;

/**
 * Computes the size in bytes of the controller's act/comb configuration table:
 * 4 bytes per two ids, 5 bytes per actuator rounded up to a word plus a 4-byte
 * header, plus the data already received. padReceiveActData uses it to check
 * the table fits the 0x80-byte act buffer before parsing it.
 */
s32 padActTableSize(PadActSizePort *port) {
    s32 idTableSize;
    s32 actTableSize;

    idTableSize = ((s32) (port->idCount + 1) >> 1) * 4;
    actTableSize = (((port->actCount * 5) + 3) & 0xFFC) + 4;
    return idTableSize + actTableSize + port->dataLength;
}
