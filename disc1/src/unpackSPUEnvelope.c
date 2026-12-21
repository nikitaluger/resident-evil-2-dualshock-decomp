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

/* Unpacks two packed SPU envelope parameter words (envParamA, envParamB) into a 12-byte envelope struct at out: stage levels at 0/2/4/6/8, a flag byte at 0xE, and 0x8000/0x4000/0x20 flag bits at 0xA/0xC/0x10. */ void unpackSPUEnvelope(s32 envParamA, u32 envParamB, void *out) {
    u32 lowWord;

    M2C_FIELD(out, s16 *, 0xA) = (s16) (envParamA & 0x8000);
    M2C_FIELD(out, s16 *, 0xC) = (s16) (envParamB & 0x8000);
    M2C_FIELD(out, s16 *, 0x10) = (s16) (envParamB & 0x4000);
    lowWord = envParamA & 0xFFFF;
    M2C_FIELD(out, s16 *, 0xE) = (s16) (envParamB & 0x20);
    M2C_FIELD(out, s16 *, 0) = (s16) ((lowWord >> 8) & 0x7F);
    M2C_FIELD(out, s16 *, 2) = (s16) ((lowWord >> 4) & 0xF);
    M2C_FIELD(out, s16 *, 4) = (s16) (envParamA & 0xF);
    M2C_FIELD(out, s16 *, 6) = (s16) ((envParamB >> 6) & 0x7F);
    M2C_FIELD(out, s16 *, 8) = (s16) (envParamB & 0x1F);
}
