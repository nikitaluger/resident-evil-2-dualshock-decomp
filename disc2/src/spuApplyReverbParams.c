/* identical to func_80080BFC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern void *gSpuRegisterBase;

/**
 * Writes the 32 SPU reverb configuration registers (0x1C0-0x1FE) from a parameter block. A register is
 * updated when the block's bitmask selects it, or all of them when the mask is zero.
 */
void spuApplyReverbParams(void *params) {
    s32 mask;
    s32 updateAll;

    mask = M2C_FIELD(params, s32 *, 0);
    updateAll = mask == 0;
    if ((updateAll != 0) || (mask & 1)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1C0) = (u16) M2C_FIELD(params, u16 *, 4);
    }
    if ((updateAll != 0) || (mask & 2)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1C2) = (u16) M2C_FIELD(params, u16 *, 6);
    }
    if ((updateAll != 0) || (mask & 4)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1C4) = (u16) M2C_FIELD(params, u16 *, 8);
    }
    if ((updateAll != 0) || (mask & 8)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1C6) = (u16) M2C_FIELD(params, u16 *, 0xA);
    }
    if ((updateAll != 0) || (mask & 0x10)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1C8) = (u16) M2C_FIELD(params, u16 *, 0xC);
    }
    if ((updateAll != 0) || (mask & 0x20)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1CA) = (u16) M2C_FIELD(params, u16 *, 0xE);
    }
    if ((updateAll != 0) || (mask & 0x40)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1CC) = (u16) M2C_FIELD(params, u16 *, 0x10);
    }
    if ((updateAll != 0) || (mask & 0x80)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1CE) = (u16) M2C_FIELD(params, u16 *, 0x12);
    }
    if ((updateAll != 0) || (mask & 0x100)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1D0) = (u16) M2C_FIELD(params, u16 *, 0x14);
    }
    if ((updateAll != 0) || (mask & 0x200)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1D2) = (u16) M2C_FIELD(params, u16 *, 0x16);
    }
    if ((updateAll != 0) || (mask & 0x400)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1D4) = (u16) M2C_FIELD(params, u16 *, 0x18);
    }
    if ((updateAll != 0) || (mask & 0x800)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1D6) = (u16) M2C_FIELD(params, u16 *, 0x1A);
    }
    if ((updateAll != 0) || (mask & 0x1000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1D8) = (u16) M2C_FIELD(params, u16 *, 0x1C);
    }
    if ((updateAll != 0) || (mask & 0x2000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1DA) = (u16) M2C_FIELD(params, u16 *, 0x1E);
    }
    if ((updateAll != 0) || (mask & 0x4000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1DC) = (u16) M2C_FIELD(params, u16 *, 0x20);
    }
    if ((updateAll != 0) || (mask & 0x8000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1DE) = (u16) M2C_FIELD(params, u16 *, 0x22);
    }
    if ((updateAll != 0) || (mask & 0x10000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1E0) = (u16) M2C_FIELD(params, u16 *, 0x24);
    }
    if ((updateAll != 0) || (mask & 0x20000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1E2) = (u16) M2C_FIELD(params, u16 *, 0x26);
    }
    if ((updateAll != 0) || (mask & 0x40000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1E4) = (u16) M2C_FIELD(params, u16 *, 0x28);
    }
    if ((updateAll != 0) || (mask & 0x80000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1E6) = (u16) M2C_FIELD(params, u16 *, 0x2A);
    }
    if ((updateAll != 0) || (mask & 0x100000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1E8) = (u16) M2C_FIELD(params, u16 *, 0x2C);
    }
    if ((updateAll != 0) || (mask & 0x200000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1EA) = (u16) M2C_FIELD(params, u16 *, 0x2E);
    }
    if ((updateAll != 0) || (mask & 0x400000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1EC) = (u16) M2C_FIELD(params, u16 *, 0x30);
    }
    if ((updateAll != 0) || (mask & 0x800000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1EE) = (u16) M2C_FIELD(params, u16 *, 0x32);
    }
    if ((updateAll != 0) || (mask & 0x01000000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1F0) = (u16) M2C_FIELD(params, u16 *, 0x34);
    }
    if ((updateAll != 0) || (mask & 0x02000000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1F2) = (u16) M2C_FIELD(params, u16 *, 0x36);
    }
    if ((updateAll != 0) || (mask & 0x04000000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1F4) = (u16) M2C_FIELD(params, u16 *, 0x38);
    }
    if ((updateAll != 0) || (mask & 0x08000000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1F6) = (u16) M2C_FIELD(params, u16 *, 0x3A);
    }
    if ((updateAll != 0) || (mask & 0x10000000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1F8) = (u16) M2C_FIELD(params, u16 *, 0x3C);
    }
    if ((updateAll != 0) || (mask & 0x20000000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1FA) = (u16) M2C_FIELD(params, u16 *, 0x3E);
    }
    if ((updateAll != 0) || (mask & 0x40000000)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1FC) = (u16) M2C_FIELD(params, u16 *, 0x40);
    }
    if ((updateAll != 0) || (mask < 0)) {
        M2C_FIELD(gSpuRegisterBase, u16 *, 0x1FE) = (u16) M2C_FIELD(params, u16 *, 0x42);
    }
}
