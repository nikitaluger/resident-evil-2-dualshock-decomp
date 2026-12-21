/* identical to func_801C1148 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void taskExit(void); /* matched callee */
M2C_UNK bgSetMode(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK taskSignal(M2C_UNK);                     /* extern */
M2C_UNK stopAllSeqAndCloseVabs();                            /* extern */
M2C_UNK bgmFadeSet(M2C_UNK, M2C_UNK);            /* extern */
extern u8 D_800CFBB8;
extern s8 D_800DFD0F;
extern s8 g_selectCursor;
extern M2C_UNK D_801C2B0C;

void func_801C1148(void) {
    bgmFadeSet(0x1E, 0x18);
    stopAllSeqAndCloseVabs();
    D_800CFBB8 = *((s8 *)((s8 *)&D_801C2B0C + 0x86 + (g_selectCursor * 0x14)));
    bgSetMode(2, 0);
    bgSetMode(1, 0);
    D_800DFD0F = 0;
    taskSignal(0);
    taskExit();
}
