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

void changeCut(u16 arg0);
extern s32 gGameStatusFlags[];
extern u8 gBgChangeFlag;

/**
 * Executes a cut-change scene command: reads the cut number (with its 0x80 flag) from the second byte
 * of the command stream, switches the cut with changeCut, sets the script-engine busy flags
 * 0x100/0x100000, and advances the stream by two bytes. The 0x80 flag clears the cut-changed flag
 * gBgChangeFlag. Returns 1 (command handled).
 */
s32 execCutChange(void *pSce) {
    u32 cutParam;
    s32 *pStatusFlags;

    pStatusFlags = gGameStatusFlags;
    *pStatusFlags |= 0x100;
    cutParam = M2C_FIELD(M2C_FIELD(pSce, u8 **, 0x1C), u8 *, 1);
    changeCut(cutParam & 0x7F);
    *pStatusFlags |= 0x100000;
    if ((cutParam & 0x80) != 0) {
        gBgChangeFlag = 0;
    }
    M2C_FIELD(pSce, u8 **, 0x1C) = M2C_FIELD(pSce, u8 **, 0x1C) + 2;
    return 1;
}
