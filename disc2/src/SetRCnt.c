/* identical to func_80095864 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s32 g_rcntBase;

/**
 * Configures a PSX root counter (spec 0-2) with a target value and mode flags.
 * Programs the counter control/target registers and returns 1 on success, 0 for invalid spec.
 */
s32 SetRCnt(s32 spec, s16 target, s32 mode) {
    s16 control;
    s32 specIdx;
    void *counter;

    specIdx = spec & 0xFFFF;
    control = 0x48;
    if (specIdx >= 3) {
        return 0;
    }
    counter = (specIdx * 0x10) + g_rcntBase;
    (*(volatile s16 *)((s8 *)counter + 4)) = 0;
    (*(volatile s16 *)((s8 *)counter + 8)) = target;
    if ((u32) specIdx < 2U) {
        if (mode & 0x10) {
            control = 0x49;
        }
        if (!(mode & 1)) {
            control |= 0x100;
        }
    } else {
        if (specIdx == 2) {
            if (!(mode & 1)) {
                control = 0x248;
            }
        }
    }
    if ((mode & 0x1000) != 0) {
        control |= 0x10;
    }
    (*(s16 *)((s8 *)((specIdx * 0x10) + g_rcntBase) + 4)) = control;
    return 1;
}
