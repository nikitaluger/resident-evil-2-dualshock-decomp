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

s32 readSeqDeltaTime(s16, s16);                        /* extern */
M2C_UNK func_80083F1C(u8, u8, s32);                 /* extern */
M2C_UNK svmSetVoiceVolPan(s16, u8, u8, u16, s32);       /* extern */
extern M2C_UNK gSeqChannels;

void seqHandleExpression(s16 arg0, s16 arg1, s32 arg2) {
    u8 temp_s1;
    void *temp_s0;
    void *temp_s3;

    temp_s0 = *(&gSeqChannels + arg0) + (arg1 * 0xB0);
    temp_s1 = M2C_FIELD(temp_s0, u8 *, 0x17);
    temp_s3 = temp_s0 + temp_s1;
    func_80083F1C(M2C_FIELD(temp_s0, u8 *, 0x26), M2C_FIELD(temp_s3, u8 *, 0x37), arg2 & 0xFF);
    svmSetVoiceVolPan((s16) (arg0 | (arg1 << 8)), M2C_FIELD(temp_s0, u8 *, 0x26), M2C_FIELD(temp_s3, u8 *, 0x37), M2C_FIELD(((temp_s1 * 2) + temp_s0), u16 *, 0x60), (s32) M2C_FIELD(temp_s3, u8 *, 0x27));
    M2C_FIELD(temp_s0, s32 *, 0x90) = readSeqDeltaTime(arg0, arg1);
}
