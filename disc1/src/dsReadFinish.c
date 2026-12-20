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

void func_8008CCA0(s32); /* matched callee */
M2C_UNK dsCQEnqueue(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8008AB74();                            /* extern */
M2C_UNK func_8008C8D8();                            /* extern */
extern s32 gDsReadMode;
extern s32 D_800AD318;
extern s32 gDsReadBusy;

void dsReadFinish(void) {
    if (gDsReadBusy == 1) {
        func_8008AB74();
        func_8008C8D8();
        if (gDsReadMode & 1) {
            func_8008CCA0(D_800AD318);
        }
        dsCQEnqueue(9, 0, 0, -1);
    }
    gDsReadBusy = 0;
}
