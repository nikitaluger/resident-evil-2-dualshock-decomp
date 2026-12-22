/* identical to func_80040EDC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/**
 * Sets up a part's rotation work block: picks the block base by part kind
 * (0xAC0 default, 0xD70 for kinds with bit0 set below 0xA, plus 0xAC for kind
 * 0xE), then clears the busy flag, sets the matrix source/dest pointers, the
 * step/accum angles, and — for rotating doors (kind 0x12) — the stepping
 * angle and a negative offset.
 */
void setupPartRotationWork(void *part) {
    s32 temp_a3;
    s32 temp_v1;
    u8 temp_a2;
    void *rotWork;

    temp_v1 = M2C_FIELD(part, s32 *, 0x198);
    temp_a2 = M2C_FIELD(part, u8 *, 8);
    rotWork = temp_v1 + 0xAC0;
    temp_a3 = temp_v1 + 0x764;
    if ((temp_a2 & 1) && (temp_a2 < 0xAU)) {
        rotWork = temp_v1 + 0xD70;
    }
    if (M2C_FIELD(part, u8 *, 8) == 0xE) {
        rotWork += 0xAC;
    }
    M2C_FIELD(rotWork, s32 *, 0x74) = (s32) (temp_a3 + 0x48);
    M2C_FIELD(rotWork, s32 *, 0) = 0;
    M2C_FIELD(rotWork, s32 *, 0x94) = temp_a3;
    M2C_FIELD(rotWork, s32 *, 0x2C) = 0;
    M2C_FIELD(rotWork, s32 *, 0x30) = 0x96;
    M2C_FIELD(rotWork, s32 *, 0x34) = 0;
    if ((M2C_FIELD(part, u16 *, 0x10E) & 0xFFF) == 0x10) {
        M2C_FIELD(rotWork, s32 *, 0x30) = 0x190;
        M2C_FIELD(rotWork, s32 *, 0x2C) = -0xC8;
    }
}
