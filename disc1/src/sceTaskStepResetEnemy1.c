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

extern void *gEnemy1Ptr;
extern s8 gEnemy1HitFlag;
extern s16 gEnemy1Life;

/* SCE task step: resets enemy 1 (flag, life, and its work entries at +0x156/+0x162) to zero/200 and advances the sub-task index by 1. */ s32 sceTaskStepResetEnemy1(void *task) {
    gEnemy1HitFlag = 0;
    gEnemy1Life = 0xC8;
    *(s16 *) ((s8 *) *(void * volatile *) &gEnemy1Ptr + 0x156) = 0xC8;
    *(s16 *) ((s8 *) *(void * volatile *) &gEnemy1Ptr + 0x162) = 0xC8;
    M2C_FIELD(task, s32 *, 0x1C) = (s32) (M2C_FIELD(task, s32 *, 0x1C) + 1);
    return 1;
}



