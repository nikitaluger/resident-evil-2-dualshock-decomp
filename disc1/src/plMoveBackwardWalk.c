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

void moveByFacingXZ(void *arg0, s32 arg1);
void updateMotionVelocity(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 Rnd(void);
s32 espCall(s32 arg0, s16 arg1, void *arg2, s16 *arg3);
s32 updateMotionSequence(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 findNearestEnemy(void *arg0, s32 arg1, s32 arg2);
void playFootstepSE(s32 arg0, s32 arg1, void *arg2);
extern u8 D_80010EEC[];
extern s32 gGameStatusFlags[];

/**
 * Handles the player's backward-walk movement: selects backwalk animation, adjusts motion when
 * blocked, advances motion/velocity, emits water splashes and footstep sounds, then moves by facing.
 */
void plMoveBackwardWalk(void *arg0, s32 arg1, s32 arg2) {
    u32 b_tmp;
    u8 mot_no;
    s16 spd_x;
    u8 u_tmp;
    s32 obstacle;
    s8 *pParts;
    u8 backwalk_mot[3] = {0, 9, 9};
    s16 esp_ofs[3];
    s32 *pStatusFlags;
    u32 *pNowSeq;

    switch (M2C_FIELD(arg0, u8 *, 6)) {
    case 0:
        mot_no = backwalk_mot[M2C_FIELD(arg0, s8 *, 0x151)];
        M2C_FIELD(arg0, u8 *, 6) = 1;
        M2C_FIELD(arg0, s32 *, 0x14C) = mot_no + 0x70000;
        pStatusFlags = &gGameStatusFlags;
        *pStatusFlags &= ~0x80;
        *pStatusFlags &= ~0x40;
        M2C_FIELD(arg0, u8 *, 0x16A) = 0;
        M2C_FIELD(arg0, s8 *, 0x16B) = 0;
        M2C_FIELD(pStatusFlags, u16 *, 0x1E) |= 2;
    case 1:
        if ((M2C_FIELD(arg0, s8 *, 0x16B) == 0) && (M2C_FIELD(arg0, s8 *, 0x151) == 0)) {
            obstacle = findNearestEnemy(arg0, 0x1388, 0x320);
            if (obstacle != 0) {
                if (M2C_FIELD(arg0, s8 *, 0x16A) == 0) {
                    u_tmp = M2C_FIELD(arg0, u8 *, 0x14D);
                    M2C_FIELD(arg0, u8 *, 0x14C) = 1;
                    M2C_FIELD(arg0, u8 *, 0x16A) = 1;
                    M2C_FIELD(arg0, u8 *, 0x14E) = 7;
                    M2C_FIELD(arg0, u8 *, 0x14D) = 0;
                    updateMotionVelocity(arg0, arg1, arg2, 0);
                    M2C_FIELD(arg0, u8 *, 0x14D) = u_tmp;
                    updateMotionVelocity(arg0, arg1, arg2, 0);
                }
            } else if (M2C_FIELD(arg0, s8 *, 0x16A) != 0) {
                b_tmp = M2C_FIELD(arg0, u8 *, 0x14D);
                M2C_FIELD(arg0, u8 *, 0x14C) = 0;
                M2C_FIELD(arg0, u8 *, 0x16A) = 0;
                M2C_FIELD(arg0, u8 *, 0x14E) = 7;
                M2C_FIELD(arg0, u8 *, 0x14D) = 0;
                u_tmp = (u8)(b_tmp / 7) * 7;
                updateMotionVelocity(arg0, arg1, arg2, 0);
                M2C_FIELD(arg0, u8 *, 0x14D) = u_tmp;
                updateMotionVelocity(arg0, arg1, arg2, 0);
            }
            M2C_FIELD(arg0, s8 *, 0x16B) = 0xF;
        }
        M2C_FIELD(arg0, s8 *, 0x16B) = M2C_FIELD(arg0, s8 *, 0x16B) - 1;
        updateMotionVelocity(arg0, arg1, arg2, 0);
        updateMotionSequence(arg0, arg1, arg2, 0x200);
        pNowSeq = (u32 *)M2C_FIELD(arg0, s32 *, 0x178);
        if ((*pNowSeq & 0x4000) != 0) {
            playFootstepSE(0, (((*pNowSeq & 0x2000)) >> 0xD) * 3 + 4, arg0);
            Room_player_flg[0] |= 2;
        }
        if ((M2C_FIELD(arg0, s16 *, 0x10C) != 0) && ((M2C_FIELD(arg0, u8 *, 0x14D) & 1) != 0)) {
            pParts = (s8 *)M2C_FIELD(arg0, s32 *, 0x198);
            esp_ofs[0] = 0;
            esp_ofs[1] = 0x12C;
            esp_ofs[2] = 0;
            if (M2C_FIELD(arg0, s16 *, 0x10C) < (M2C_FIELD(pParts, s32 *, 0x7C4) + 0x12C)) {
                espCall(((Rnd() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(arg0, s16 *, 0x76), pParts + 0x7AC, esp_ofs);
            }
            pParts = (s8 *)M2C_FIELD(arg0, s32 *, 0x198);
            if (M2C_FIELD(arg0, s16 *, 0x10C) < (M2C_FIELD(pParts, s32 *, 0x9C8) + 0x12C)) {
                espCall(((Rnd() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(arg0, s16 *, 0x76), pParts + 0x9B0, esp_ofs);
            }
        }
        break;
    }
    if (M2C_FIELD(arg0, s16 *, 0x10C) < (M2C_FIELD(arg0, s16 *, 0x1C2) - 0x1F4)) {
        spd_x = M2C_FIELD(arg0, s16 *, 0x144);
        M2C_FIELD(arg0, s16 *, 0x144) = spd_x - spd_x / 3;
    }
    moveByFacingXZ(arg0, 0);
}
