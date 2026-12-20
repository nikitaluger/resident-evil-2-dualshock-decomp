/* identical to func_8008AB2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 2) (matched), with its names changed by decompdecomp */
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

void cdEnableSystem(void); /* matched callee */
M2C_UNK cdDisableSystem();                            /* extern */
M2C_UNK func_8008C8D8(M2C_UNK *, s32);              /* extern */
extern M2C_UNK gDsQueue;
extern s32 gDsQueueHead;
extern s32 gDsQueueCurrent;
extern s32 gDsQueueCount;

void func_8008AB74(void) {
    M2C_UNK *var_a0;
    s32 var_a1;
    s32 var_v1;
    void *var_v0;

    cdDisableSystem();
    var_a1 = 0;
    var_a0 = &gDsQueue;
    gDsQueueCount = 0;
    gDsQueueCurrent = 0;
    gDsQueueHead = 0;
    do {
        var_v1 = 3;
        var_v0 = (s8 *) var_a0 + 3;
        M2C_FIELD(var_a0, s32 *, 0) = 0;
        M2C_FIELD(var_a0, s8 *, 4) = 0;
loop_2:
        M2C_FIELD(var_v0, s8 *, 5) = 0;
        var_v1 -= 1;
        var_v0 -= 1;
        if (var_v1 >= 0) {
            goto loop_2;
        }
        M2C_FIELD(var_a0, s32 *, 0xC) = 0;
        M2C_FIELD(var_a0, s32 *, 0x10) = 0;
        M2C_FIELD(var_a0, s32 *, 0x14) = 0;
        var_a1 += 1;
        var_a0 += 6;
    } while (var_a1 < 8);
    func_8008C8D8(var_a0, var_a1);
    cdEnableSystem();
}
