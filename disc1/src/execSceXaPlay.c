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

void startCdXaPlayback(u8 arg0, u16 arg1);
extern s32 gGameStatusFlags[];

/**
 * CD-XA audio opcode: starts XA playback with the track byte and the 16-bit
 * parameter that follow the opcode, raises the audio status flag and advances
 * the script pointer past the four-byte command. Returns 1 to keep dispatching.
 */
s32 execSceXaPlay(SceCmdStream *pSce) {
    startCdXaPlayback(pSce->Data[1], *(u16 *)(pSce->Data + 2));
    gGameStatusFlags[0] |= 0x20;
    pSce->Data += 4;
    return 1;
}
