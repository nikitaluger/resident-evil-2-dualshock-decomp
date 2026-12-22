/* identical to fadeAdjust in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern u8 gDrawBufferId;
extern char gFades[];

/* Writes the fade slot for the current draw buffer: the fade level, a color word holding the blend amount plus the fade flag bits, and an optional 8-byte rectangle (default cleared with a fixed tile). */ void fadeAdjust(u32 slot, u32 level, u32 color, void *rect) {
    u32 bgColor;
    u8 blend;
    s8 *fadeSlot;

    fadeSlot = (s8 *)gFades + slot * 0x4C;
    blend = M2C_FIELD(fadeSlot, u8 *, 0x13);
    M2C_FIELD(fadeSlot, s16 *, 0) = (s16)level;
    bgColor = color | blend << 0x18;
    M2C_FIELD(fadeSlot, s32 *, (gDrawBufferId * 0x10) + 0x10) = bgColor;
    if (rect != NULL) {
        M2C_FIELD(fadeSlot, s32 *, 0x44) = M2C_FIELD(rect, s32 *, 0);
        M2C_FIELD(fadeSlot, s32 *, 0x48) = M2C_FIELD(rect, s32 *, 4);
    } else {
        M2C_FIELD(fadeSlot, s32 *, 0x44) = 0;
        M2C_FIELD(fadeSlot, s32 *, 0x48) = 0xF00140;
    }
}
