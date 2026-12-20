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

void func_8007D650(void); /* matched callee */
M2C_UNK func_8007CE70(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK func_8007D298(s16, s16);                    /* extern */
M2C_UNK func_8007D2E8(s16, s16);                    /* extern */
M2C_UNK spuSetSerialVolume(M2C_UNK, s16, s16);           /* extern */
extern s16 D_800D4C78;
extern s16 D_800D4C7A;
extern s16 D_800D765C;
extern s16 D_800D765E;
extern s16 D_800DCB9C;
extern s16 D_800DCB9E;

void func_8005990C(s32 arg0) {
    if (arg0 & 0xFF) {
        func_8007D650();
    }
    func_8007D298(D_800DCB9C, D_800DCB9E);
    func_8007D2E8(D_800D765C, D_800D765E);
    func_8007CE70(0, 0, 0);
    spuSetSerialVolume(0, D_800D4C78, D_800D4C7A);
}
