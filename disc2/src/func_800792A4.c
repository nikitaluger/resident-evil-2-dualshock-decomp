/* identical to func_800792EC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_80079320(s32); /* matched callee */
s32 func_8009569C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_800956DC(s32);                         /* extern */
M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
extern s32 D_800AB23C;
extern s32 D_800AB6A4;
extern M2C_UNK spuWaitDma;

void func_800792A4(void) {
    s32 temp_v0;

    if (D_800AB6A4 == 0) {
        D_800AB6A4 = 1;
        EnterCriticalSection();
        func_80079320((s32) &spuWaitDma);
        temp_v0 = func_8009569C(0xF0000009, 0x20, 0x2000, 0);
        D_800AB23C = temp_v0;
        func_800956DC(temp_v0);
        ExitCriticalSection();
    }
}
