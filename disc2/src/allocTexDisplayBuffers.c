/* identical to func_8002C94C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_8009569C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_800956DC(s32);                         /* extern */
M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
extern s32 D_800D7650;
extern s32 D_800D77E0;
extern s32 D_800D77E4;
extern s32 D_800D77E8;
extern s32 D_800D8C8C;
extern s32 D_800D8C94;
extern s32 D_800D8C98;

/**
 * Allocates the seven texture display buffer handles under a critical section, then clears each
 * buffer. The handles stay live for the renderer and are released by func_801C35DC / func_801C3634 on
 * teardown.
 */
void allocTexDisplayBuffers(void) {
    EnterCriticalSection();
    D_800D7650 = func_8009569C(0xF4000001, 4, 0x2000, 0);
    D_800D77E0 = func_8009569C(0xF4000001, 0x100, 0x2000, 0);
    D_800D77E4 = func_8009569C(0xF4000001, 0x2000, 0x2000, 0);
    D_800D77E8 = func_8009569C(0xF4000001, 0x8000, 0x2000, 0);
    D_800D8C8C = func_8009569C(0xF0000011, 4, 0x2000, 0);
    D_800D8C94 = func_8009569C(0xF0000011, 0x100, 0x2000, 0);
    D_800D8C98 = func_8009569C(0xF0000011, 0x8000, 0x2000, 0);
    ExitCriticalSection();
    func_800956DC(D_800D7650);
    func_800956DC(D_800D77E0);
    func_800956DC(D_800D77E4);
    func_800956DC(D_800D77E8);
    func_800956DC(D_800D8C8C);
    func_800956DC(D_800D8C94);
    func_800956DC(D_800D8C98);
}
