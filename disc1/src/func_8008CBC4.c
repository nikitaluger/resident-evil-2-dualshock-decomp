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

u8 func_8008B134(void); /* matched callee */
void * func_8008B144(void); /* matched callee */
u8 func_8008B164(void); /* matched callee */
s32 CdPosToInt(void *); /* matched callee */
M2C_UNK DsQueueCommandForPos(s32, void *, s32, M2C_UNK *, s32); /* extern */
M2C_UNK setDsEventHook(M2C_UNK);                     /* extern */
extern s32 D_800AD32C;
extern M2C_UNK func_8008CC44;

void func_8008CBC4(void) {
    s32 temp_s0;
    void *temp_s1;

    setDsEventHook(0);
    D_800AD32C = CdPosToInt(func_8008B144());
    temp_s0 = func_8008B134() & 0xFF;
    temp_s1 = func_8008B144();
    DsQueueCommandForPos(temp_s0, temp_s1, func_8008B164() & 0xFF, &func_8008CC44, -1);
}
