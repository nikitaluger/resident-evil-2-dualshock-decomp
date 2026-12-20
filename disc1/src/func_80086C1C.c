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

s32 func_80086E44(s32); /* matched callee */
void func_80087264(s32); /* matched callee */
void func_8008CCA0(s32); /* matched callee */
M2C_UNK setDsEventHook(M2C_UNK);                     /* extern */
M2C_UNK func_800957A4();                            /* extern */
M2C_UNK func_800957B4();                            /* extern */
extern s8 *D_800ACD54;
extern s8 *D_800ACD60;
extern s32 D_800ACE10;

void func_80086C1C(void) {
    func_800957A4();
    if (D_800ACE10 == 1) {
        func_8008CCA0(0);
        setDsEventHook(0);
    } else {
        func_80087264(0);
        func_80086E44(0);
    }
    *D_800ACD54 = 0;
    *(volatile s8 *)D_800ACD60 = 0;
    func_800957B4();
}
