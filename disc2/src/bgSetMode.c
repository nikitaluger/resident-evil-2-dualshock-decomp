/* identical to bgSetMode in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern char dispEnvTable[];

/**
 * Stores the background drawing mode at dispEnvTable+0x274. In mode 2 it also programs both 0x98-byte
 * display layers: their 0x8C field gets value while 0x90 is cleared and 0x94 is set to 0xF00140.
 */
void bgSetMode(u32 mode, u32 value) {
    s8 *dispEnv = (s8 *)dispEnvTable;
    u32 layer;

    M2C_FIELD(dispEnv, u8 *, 0x274) = (u8)mode;
    if (mode == 2) {
        for (layer = 0; layer < 2; layer++) {
            M2C_FIELD(dispEnv, s32 *, (layer * 0x98) + 0x8C) = value;
            M2C_FIELD(dispEnv, s32 *, (layer * 0x98) + 0x90) = 0;
            M2C_FIELD(dispEnv, s32 *, (layer * 0x98) + 0x94) = 0xF00140;
        }
    }
}
