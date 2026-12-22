extern u16 gActorClimbFlag[];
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

s32 advanceAnimationFrame(void *arg0, u32 arg1, u32 arg2, s32 arg3);
void moveActorByVelocity(void *arg0, s32 arg1);
s32 scaCheckCollision(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void checkScaCollision(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSound(s32 arg0, s32 arg1, void *arg2);
extern s32 gGameStatusFlag;
extern void *g_pEnemy;
extern s16 D_800A2608[];

/**
 * Player drop/fall state machine: plays the step-off animation, applies gravity until the floor is
 * hit, lands with a footstep sound and collision check, then returns to the idle/walk state.
 */
void updatePlayerDrop(register void *arg0) {
    u8 nextState;
    u8 curFrame;
    s16 fallTick;
    u8 targetFrame;
    u32 animResult;
    u32 modelId;

    switch (M2C_FIELD(arg0, u8 *, 7)) {
    case 0:
        M2C_FIELD(arg0, u8 *, 7) = 1;
        M2C_FIELD(arg0, u8 *, 0x14C) = 7;
        M2C_FIELD(arg0, u8 *, 0x14E) = 7;
        M2C_FIELD(arg0, u8 *, 0x14D) = 0;
        M2C_FIELD(arg0, u32 *, 0) |= 4;
    case 1:
        advanceAnimationFrame(arg0, M2C_FIELD(arg0, u32 *, 0x190), M2C_FIELD(arg0, u32 *, 0x194), 0x200);
        if (M2C_FIELD(arg0, u8 *, 8) == 0x45 || M2C_FIELD(arg0, u8 *, 8) == 0x4F) {
            curFrame = M2C_FIELD(arg0, u8 *, 0x14D);
            targetFrame = 0x1D;
        } else {
            curFrame = M2C_FIELD(arg0, u8 *, 0x14D);
            targetFrame = 0x0E;
        }
        if (curFrame == targetFrame) {
            M2C_FIELD(arg0, u8 *, 7) = 2;
        }
        break;
    case 2:
        M2C_FIELD(arg0, u8 *, 7) = 3;
        M2C_FIELD(arg0, u8 *, 0x14C) = 8;
        modelId = M2C_FIELD(arg0, u8 *, 8);
        M2C_FIELD(arg0, u8 *, 0x14D) = 0;
        M2C_FIELD(arg0, u8 *, 0x14E) = 0;
        M2C_FIELD(arg0, s16 *, 0x158) = 0;
        M2C_FIELD(arg0, u8 *, 0x1D3) |= 0x80;
        if (modelId < 0x10) {
            M2C_FIELD(arg0, s16 *, 0x144) = D_800A2608[modelId + 0x10];
        } else {
            M2C_FIELD(arg0, s16 *, 0x144) = D_800A2608[modelId - 0x40];
        }
        M2C_FIELD(arg0, s16 *, 0x148) = 0;
        moveActorByVelocity(arg0, 0);
        M2C_FIELD(arg0, s32 *, 0x3C) = M2C_FIELD(arg0, s32 *, 0x3C) + 0x226;
        M2C_FIELD(arg0, u8 *, 0x106) -= 1;
        M2C_FIELD(arg0, s16 *, 0x44) = M2C_FIELD(arg0, s16 *, 0x118) = M2C_FIELD(arg0, s16 *, 0x38);
        M2C_FIELD(arg0, s16 *, 0x48) = M2C_FIELD(arg0, s16 *, 0x11A) = M2C_FIELD(arg0, s16 *, 0x40);
        M2C_FIELD(arg0, s16 *, 0x46) = (s16)M2C_FIELD(arg0, s32 *, 0x3C);
        M2C_FIELD(arg0, s16 *, 0x158) = 5;
    case 3:
        fallTick = M2C_FIELD(arg0, s16 *, 0x158);
        M2C_FIELD(arg0, s16 *, 0x158) = fallTick + 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = M2C_FIELD(arg0, s32 *, 0x3C) + fallTick * 0x1E;
        M2C_FIELD(arg0, s16 *, 0x1C2) = (s16)scaCheckCollision((u8 *)arg0 + 0x38, 400, 0x8000, 1);
        M2C_FIELD(arg0, u8 *, 0x106) = (u8)(M2C_FIELD(arg0, s32 *, 0x3C) / -0x708);
        M2C_FIELD(arg0, s16 *, 0x44) = M2C_FIELD(arg0, s16 *, 0x118) = M2C_FIELD(arg0, s16 *, 0x38);
        M2C_FIELD(arg0, s16 *, 0x48) = M2C_FIELD(arg0, s16 *, 0x11A) = M2C_FIELD(arg0, s16 *, 0x40);
        M2C_FIELD(arg0, s16 *, 0x46) = (s16)M2C_FIELD(arg0, s32 *, 0x3C);
        checkScaCollision((u8 *)arg0 + 0x38, 400, 1 << (M2C_FIELD(arg0, s32 *, 0x3C) / -0x708), 0x8000);
        advanceAnimationFrame(arg0, M2C_FIELD(arg0, u32 *, 0x190), M2C_FIELD(arg0, u32 *, 0x194), 0x200);
        if (M2C_FIELD(arg0, s16 *, 0x1C2) - 300 < M2C_FIELD(arg0, s32 *, 0x3C)) {
            M2C_FIELD(arg0, u8 *, 7) = 4;
        }
        break;
    case 4:
        M2C_FIELD(arg0, u8 *, 7) = 5;
        M2C_FIELD(arg0, u8 *, 0x14C) = 9;
        if (4 < (M2C_FIELD(arg0, u8 *, 6) & 0xC)) {
            M2C_FIELD(arg0, u8 *, 0x14C) = 7;
        }
        M2C_FIELD(arg0, u8 *, 0x14D) = 4;
        M2C_FIELD(arg0, u8 *, 0x14E) = 7;
        M2C_FIELD(arg0, s32 *, 0x3C) = M2C_FIELD(arg0, s16 *, 0x1C2);
        M2C_FIELD(arg0, u8 *, 0x1D3) &= 0x7F;
        M2C_FIELD(arg0, u32 *, 0) &= ~4;
        playFootstepSound(1, 4, arg0);
        gActorClimbFlag[0] |= 4;
    case 5:
        M2C_FIELD(arg0, u8 *, 0x106) = (u8)(M2C_FIELD(arg0, s32 *, 0x3C) / -0x708);
        animResult = advanceAnimationFrame(arg0, M2C_FIELD(arg0, u32 *, 0x190), M2C_FIELD(arg0, u32 *, 0x194), 0x200);
        M2C_FIELD(arg0, u8 *, 7) = M2C_FIELD(arg0, u8 *, 7) + (u8)animResult;
        break;
    case 6:
        if (((gGameStatusFlag & 0x10000000) == 0) || (arg0 != g_pEnemy)) {
            if (M2C_FIELD(arg0, u8 *, 5) == 0x17) {
                nextState = (M2C_FIELD(arg0, u8 *, 5) = 4);
            } else {
                nextState = (M2C_FIELD(arg0, u8 *, 5) = 5);
            }
            M2C_FIELD(arg0, u8 *, 5) = nextState;
        } else {
            M2C_FIELD(arg0, u8 *, 5) = 0;
        }
        M2C_FIELD(arg0, u8 *, 6) = 0;
        M2C_FIELD(arg0, u8 *, 7) = 0;
        break;
    }
}
