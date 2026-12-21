/* identical to fadeSet in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void setDrawMode(void *arg0, s32 arg1, s32 arg2, u32 arg3, void *arg4);
extern char gFades[];

/* Fills one fade entry in the fade table with its attributes, offsets, mask/prio bits, draw modes and bias; returns nothing. */ void fadeSet(u16 Attr, s16 Add, u32 Mask, u32 Pri) {
    s8 *fade;
    u16 bias;

    fade = (s8 *)gFades + (u8)Attr * 0x4C;
    M2C_FIELD(fade, s16 *, 2) = Add;
    M2C_FIELD(fade, u8 *, 4) = (u8)(Attr >> 8);
    M2C_FIELD(fade, u8 *, 8) = (u8)Pri;
    if ((Mask & 4) != 0) {
        M2C_FIELD(fade, u8 *, 5) = 0xFF;
    } else {
        M2C_FIELD(fade, u8 *, 5) = 0;
    }
    M2C_FIELD(fade, u8 *, 6) = (Mask & 2) == 0 ? 0 : 0xFF;
    if ((Mask & 1) != 0) {
        M2C_FIELD(fade, u8 *, 7) = 0xFF;
    } else {
        M2C_FIELD(fade, u8 *, 7) = 0;
    }
    setDrawMode(fade + 0x2C, 1, 0, (u32)M2C_FIELD(fade, u8 *, 4) << 5, NULL);
    setDrawMode(fade + 0x38, 1, 0, (u32)M2C_FIELD(fade, u8 *, 4) << 5, NULL);
    M2C_FIELD(fade, s32 *, 0x48) = 0xF00140;
    M2C_FIELD(fade, s32 *, 0x44) = 0;
    if (0 > (s32)((s16)(s16)Add << 0x10)) {
        bias = -0x8000;
        M2C_FIELD(fade, s16 *, 0) = Add + bias;
    } else {
        M2C_FIELD(fade, s16 *, 0) = 0;
    }
}
