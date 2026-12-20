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

M2C_UNK setFadeMode(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_8002C350(M2C_UNK);                         /* extern */
M2C_UNK TaskSleep(M2C_UNK);                     /* extern */
M2C_UNK drawSelectMenuModels();                            /* extern */
M2C_UNK updateMotionWorks();                            /* extern */
M2C_UNK stepSelectMenuLoadSequence();                            /* extern */
extern M2C_UNK pEnemy;
extern s8 gSelectMenuState;
extern M2C_UNK checkMemoryCardFormat;

void func_801C0B78(void) {
    s8 var_v0;
    void *temp_a0;

    temp_a0 = *(&pEnemy + gSelectMenuState);
    if (gSelectMenuState != 0) {
        M2C_FIELD(temp_a0, s32 *, 0x14C) = 2;
        var_v0 = 3;
    } else {
        M2C_FIELD(temp_a0, s32 *, 0x14C) = 1;
        var_v0 = 1;
    }
    M2C_FIELD(temp_a0, s8 *, 6) = var_v0;
    setFadeMode(0x100, -0x400, 7, 1);
loop_4:
    if (func_8002C350(0) == 0) {
        updateMotionWorks();
        drawSelectMenuModels();
        stepSelectMenuLoadSequence();
        TaskSleep(1);
        goto loop_4;
    }
    setFadeMode(0x200, 0xC00, 7, 1);
    M2C_FIELD(&checkMemoryCardFormat, s8 *, 0x40) = 4;
}
