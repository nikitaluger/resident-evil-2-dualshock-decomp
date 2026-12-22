/* identical to func_80078F44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK spuTransfer();           /* extern */
extern u16 g_spuMemAddr;
extern s32 gSpuAddrShift;

/**
 * Reads data from the current SPU transfer address into main RAM via SPU DMA read mode and returns the
 * transferred byte count.
 */
s32 spuDmaReadTransfer(s32 dst, s32 size) {
    spuTransfer(2, g_spuMemAddr << gSpuAddrShift);
    spuTransfer(0);
    spuTransfer(3, dst, size);
    return size;
}
