/* identical to func_80039B30 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern void *gMessageWork;
extern u16 gMsgWinSpriteInitTbl;
extern u16 gMsgWinBaseY;

/**
 * Initialises the message-window work block. It stores the border flag, width, height and colour, sets
 * the window's X/Y position from the base origins plus the standard 0x30/0x8E offsets, and resets the
 * state fields used by the window animation.
 */
void setupMessageWindow(u32 borderFlag, u32 width, u32 height, u32 color) {
    s8 *msgWork;
    u16 baseY;

    msgWork = (s8 *)gMessageWork;
    M2C_FIELD(msgWork, u8 *, 0x30F) = (u8)borderFlag;
    M2C_FIELD(msgWork, u8 *, 0x30E) = (u8)color;
    M2C_FIELD(msgWork, u16 *, 0x300) = gMsgWinSpriteInitTbl + 0x30;
    baseY = gMsgWinBaseY;
    M2C_FIELD(msgWork, u16 *, 0x304) = (u16)width;
    M2C_FIELD(msgWork, u16 *, 0x306) = (u16)height;
    M2C_FIELD(msgWork, u8 *, 0x31F) = (u8)borderFlag;
    M2C_FIELD(msgWork, u8 *, 2) = 1;
    M2C_FIELD(msgWork, u8 *, 3) = 0;
    M2C_FIELD(msgWork, u8 *, 0x2DE) = 0;
    M2C_FIELD(msgWork, u16 *, 0x302) = baseY + 0x8E;
}
