/* identical to func_800976D4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

M2C_UNK padExecCommand(void *, u8);                  /* extern */
extern M2C_UNK (*D_800C3970)(s32);
extern M2C_UNK (*D_800C3984)();
extern M2C_UNK (*D_800C3988)();
extern s32 D_800C3994;
extern s32 gPadPortIndex;
extern s32 D_800C39A8;
extern s32 D_800C39D8;

/**
 * Advances a SIO/pad transfer state: runs port-select callbacks when active, optionally issues two
 * setup calls through the transfer callback, then sends the next command byte (or 0x42 when none is
 * set).
 */
void sioTransferAdvanceState(void *arg0) {

    if ((gPadPortIndex == D_800C39A8) && (D_800C3994 != 0)) {
        D_800C3988();
        D_800C3984();
    }
    if (D_800C39D8 != 0) {
        D_800C3970(M2C_FIELD(arg0, s32 *, 0xC));
        D_800C3970(M2C_FIELD(arg0, s32 *, 0xC) + 0xF0);
    }
    if (M2C_FIELD(arg0, u8 *, 0x36) == 0) {
        padExecCommand(arg0, 0x42);
    } else {
        padExecCommand(arg0, M2C_FIELD(arg0, u8 *, 0x36));
    }
}
