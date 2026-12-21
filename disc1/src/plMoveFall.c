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
extern signed char D_80010EE4[];
s32 moveByFacingXZ();
s32 updateMotionVelocity();
s32 Rnd();
s32 espCall();
s32 updateMotionSequence();
s32 playFootstepSE();
extern s32 gGameStatusFlags[];
typedef struct { s8 a; s8 b; s8 c; } Rot3;
typedef struct { u8 pad[0x1E]; u16 f; } SCf;

/**
 * Updates the player fall movement state: initializes fall timer/flags, advances motion and footstep
 * effects, spawns impact effects, and applies movement by facing.
 */
void plMoveFall(void *player) {
    Rot3 fallTimers;
    s16 sp18[3];
    s32 statusFlags;
    s32 motionFlags;
    u16 playerFlg;
    u8 state;
    void *work;
    void *work2;
    void *work3;

    fallTimers = *(Rot3 *)D_80010EE4;
    state = M2C_FIELD(player, u8 *, 6);
    if (state != 0) {
        if (state != 1) {

        } else {
            goto block_4;
        }
    } else {
        M2C_FIELD(player, s32 *, 0x14C) = (s32) ((u8) ((s8 *)&fallTimers)[M2C_FIELD(player, s8 *, 0x151)] + 0x70000);
        M2C_FIELD(player, u8 *, 6) = 1U;
        statusFlags = gGameStatusFlags[0];
        statusFlags &= ~0x80;
        playerFlg = ((SCf *)gGameStatusFlags)->f;
        statusFlags &= ~0x40;
        gGameStatusFlags[0] = statusFlags;
        Room_player_flg[0] = playerFlg | 4;
block_4:
        updateMotionVelocity(player, M2C_FIELD(player, s32 *, 0x180), M2C_FIELD(player, s32 *, 0x184), 0);
        updateMotionSequence(player, M2C_FIELD(player, s32 *, 0x180), M2C_FIELD(player, s32 *, 0x184), 0x200);
        motionFlags = *M2C_FIELD(player, s32 **, 0x178);
        if (motionFlags & 0x4000) {
            playFootstepSE(1, (((u32) (motionFlags & 0x2000) >> 0xD) * 3) + 4, player);
            Room_player_flg[0] |= 4;
        }
        if ((M2C_FIELD(player, s16 *, 0x10C) != 0) && (M2C_FIELD(player, u8 *, 0x14D) & 1)) {
            work = M2C_FIELD(player, s32 **, 0x198);
            sp18[0] = 0;
            sp18[1] = 0x12C;
            sp18[2] = 0;
            if (M2C_FIELD(player, s16 *, 0x10C) < (M2C_FIELD(work, s32 *, 0x7C4) + 0x12C)) {
                espCall(((Rnd() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(player, s16 *, 0x76), work + 0x7AC, sp18);
            }
            work2 = M2C_FIELD(player, s32 **, 0x198);
            if (M2C_FIELD(player, s16 *, 0x10C) < (M2C_FIELD(work2, s32 *, 0x9C8) + 0x12C)) {
                espCall(((Rnd() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(player, s16 *, 0x76), work2 + 0x9B0, sp18);
            }
        }
        if ((M2C_FIELD(player, u8 *, 8) == 0xD) && ((M2C_FIELD(player, u8 *, 0x14D) & 7) == 7)) {
            work3 = M2C_FIELD(player, s32 **, 0x198);
            sp18[0] = 0x100 - (Rnd() * 2);
            sp18[1] = -0x2E8 - (Rnd() * 2);
            sp18[2] = 0x100 - (Rnd() * 2);
            {
                s32 tmp = (Rnd() * 2) - 0x900;
                espCall(0x01262000, M2C_FIELD(player, s16 *, 0x76) - tmp, work3 + 0x48, sp18);
            }
        }
    }
    if (M2C_FIELD(player, s8 *, 0x151) < 2) {
        M2C_FIELD(player, u16 *, 0x144) -= 0x11;
    }
    if (M2C_FIELD(player, s16 *, 0x10C) < (M2C_FIELD(player, s16 *, 0x1C2) - 0x1F4)) {
        M2C_FIELD(player, u16 *, 0x144) -= (s16) M2C_FIELD(player, u16 *, 0x144) / 3;
    }
    moveByFacingXZ(player, 0);
}
