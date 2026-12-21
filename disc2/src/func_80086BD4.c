/* identical to func_80086C1C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80086DFC(s32); /* matched callee */
void func_8008721C(s32); /* matched callee */
void func_8008CC58(s32); /* matched callee */
M2C_UNK cdSetSyncCallback(M2C_UNK);                     /* extern */
M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
extern s8 *D_800ACD10;
extern s8 *D_800ACD1C;
extern s32 D_800ACDCC;

void func_80086BD4(void) {
    EnterCriticalSection();
    if (D_800ACDCC == 1) {
        func_8008CC58(0);
        cdSetSyncCallback(0);
    } else {
        func_8008721C(0);
        func_80086DFC(0);
    }
    *D_800ACD10 = 0;
    *(volatile s8 *)D_800ACD1C = 0;
    ExitCriticalSection();
}
