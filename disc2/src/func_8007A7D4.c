/* identical to func_8007A81C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 seqReadDeltaTime(s16, s16);                        /* extern */
extern M2C_UNK gSeqTrackWork;

void func_8007A7D4(s16 arg0, s16 arg1) {
    u8 *temp_v1;
    void *temp_s0;

    temp_s0 = *(&gSeqTrackWork + arg0) + (arg1 * 0xB0);
    temp_v1 = M2C_FIELD(temp_s0, u8 **, 0);
    M2C_FIELD(temp_s0, u8 **, 0) = (u8 *) (temp_v1 + 1);
    M2C_FIELD(temp_s0, u8 *, 0x26) = (u8) *temp_v1;
    M2C_FIELD(temp_s0, s32 *, 0x90) = seqReadDeltaTime(arg0, arg1);
}
