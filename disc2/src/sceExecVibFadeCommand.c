/* identical to func_800593E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK padVibFadeSet(u16, u8, u8, u16);            /* extern */

typedef struct {
    char pad0[0x1C];
    void *m1C;
} SceTask;

typedef struct {
    char pad0[0x2];
    u8 startMag;
    u8 targetMag;
    u16 duration;
    u16 step;
} VibFadeCmd;

/**
 * Script command: starts a controller vibration fade using duration/start/target/step values from the script stream.
 */
s32 sceExecVibFadeCommand(void *arg0) {
    void *data;

    data = (((SceTask *) arg0)->m1C);
    padVibFadeSet((((VibFadeCmd *) data)->duration), (((VibFadeCmd *) data)->startMag), (((VibFadeCmd *) data)->targetMag), (((VibFadeCmd *) data)->step));
    (((SceTask *) arg0)->m1C) = (void *) ((((SceTask *) arg0)->m1C) + 8);
    return 1;
}
