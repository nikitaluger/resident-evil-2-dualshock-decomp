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

s32 checkMirrorCutPlane();
extern void *pRoom;
extern u8 gMirrorFlag;
extern s16 gCutNo;

void cullMirrorParts(void *arg0) {
    char *var_s0;
    s32 temp_s2;
    s32 temp_v1;
    u8 temp_s3;
    u32 var_s1;

    var_s0 = M2C_FIELD(arg0, s32 **, 0x1A4);
    var_s1 = M2C_FIELD(arg0, u8 *, 0x107);
    temp_s3 = gMirrorFlag;
    temp_s2 = M2C_FIELD(pRoom, s32 *, 0x24) + (gCutNo << 5);
    do {
        temp_v1 = *(s32 *)var_s0;
        if (temp_v1 & 0x8000) {
            *(s32 *)var_s0 = temp_v1 & ~0x4000;
            if (!(checkMirrorCutPlane(temp_s2, temp_s3 & 0xFF, var_s0 + 0x5C) & 0xFF)) {
                *(s32 *)var_s0 |= 0x4000;
            }
        }
        var_s1 -= 1;
        var_s0 += 0xAC;
    } while (var_s1 != 0);
}


