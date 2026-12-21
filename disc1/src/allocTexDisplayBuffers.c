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

s32 func_800956E4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80095724(s32);                         /* extern */
M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
extern s32 gSpuTransferCh0;
extern s32 gSpuTransferCh1;
extern s32 gSpuTransferCh2;
extern s32 gSpuTransferCh3;
extern s32 gSpuTransferStatus0;
extern s32 gSpuTransferStatus1;
extern s32 gSpuTransferStatus2;

/**
 * Allocates the seven texture display buffers during resource init: four with format word 0xF4000001
 * (sizes 4, 0x100, 0x2000, 0x8000) and three with 0xF0000011 (sizes 4, 0x100, 0x8000), each
 * 0x2000-aligned, stores the handles in globals, then registers them all with func_80095724. The
 * allocation/registration is bracketed by EnterCriticalSection and ExitCriticalSection.
 */
void allocTexDisplayBuffers(void) {
    EnterCriticalSection();
    gSpuTransferCh0 = func_800956E4(0xF4000001, 4, 0x2000, 0);
    gSpuTransferCh1 = func_800956E4(0xF4000001, 0x100, 0x2000, 0);
    gSpuTransferCh2 = func_800956E4(0xF4000001, 0x2000, 0x2000, 0);
    gSpuTransferCh3 = func_800956E4(0xF4000001, 0x8000, 0x2000, 0);
    gSpuTransferStatus0 = func_800956E4(0xF0000011, 4, 0x2000, 0);
    gSpuTransferStatus1 = func_800956E4(0xF0000011, 0x100, 0x2000, 0);
    gSpuTransferStatus2 = func_800956E4(0xF0000011, 0x8000, 0x2000, 0);
    ExitCriticalSection();
    func_80095724(gSpuTransferCh0);
    func_80095724(gSpuTransferCh1);
    func_80095724(gSpuTransferCh2);
    func_80095724(gSpuTransferCh3);
    func_80095724(gSpuTransferStatus0);
    func_80095724(gSpuTransferStatus1);
    func_80095724(gSpuTransferStatus2);
}
