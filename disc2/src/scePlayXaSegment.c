/* identical to func_80058028 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void xaPlaySegment(u8 arg0, u16 arg1);
extern s32 gGameStatusFlag[];

/**
 * SCE opcode that starts XA audio playback.
 * Reads XA track/channel parameters from the script stream, marks game status bit 0x20,
 * and advances the script pointer by 4 bytes.
 */
s32 scePlayXaSegment(void *pTask) {
    xaPlaySegment(M2C_FIELD(M2C_FIELD(pTask, u8 **, 0x1C), u8 *, 1), M2C_FIELD(M2C_FIELD(pTask, u8 **, 0x1C), u16 *, 2));
    gGameStatusFlag[0] |= 0x20;
    M2C_FIELD(pTask, u8 **, 0x1C) = M2C_FIELD(pTask, u8 **, 0x1C) + 4;
    return 1;
}
