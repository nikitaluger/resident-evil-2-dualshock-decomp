/* identical to func_8003208C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8009570C(s32);                         /* extern */
M2C_UNK func_8009571C(M2C_UNK);                     /* extern */
M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
extern void *gCurrentTask;

void func_800320A8(s32 arg0) {
    void *temp_s0;

    temp_s0 = gCurrentTask;
    M2C_FIELD(temp_s0, s16 *, 0) = 2;
    M2C_FIELD(temp_s0, s32 *, 4) = arg0;
    EnterCriticalSection();
    func_8009570C(M2C_FIELD(temp_s0, s32 *, 8));
    ExitCriticalSection();
    func_8009571C(0xFF000000);
}
