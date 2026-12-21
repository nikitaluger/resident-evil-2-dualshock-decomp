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

s32 updateMotionSequence(void *arg0, u32 arg1, u32 arg2, s32 arg3);
void moveByFacingXZ(void *arg0, s32 arg1);
s32 scaCheckFloor(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void Sca_ck_hit(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSE(s32 arg0, s32 arg1, void *arg2);
extern s32 gGameStatusFlags;
extern void *gEnemy1Ptr;
extern s16 D_800A264C[];

/**
 * Handles the player drop-down/fall state machine: plays the step-off motion, applies gravity until
 * floor contact, lands with a footstep sound, then returns to the appropriate idle/walk state.
 */
void updatePlayerDropDown(register void *arg0) {
    u8 next_state;
    u8 cnt;
    s16 tick;
    u8 tgt;
    u32 res;
    u32 id;

    switch (M2C_FIELD(arg0, u8 *, 7)) {
    case 0:
        M2C_FIELD(arg0, u8 *, 7) = 1;
        M2C_FIELD(arg0, u8 *, 0x14C) = 7;
        M2C_FIELD(arg0, u8 *, 0x14E) = 7;
        M2C_FIELD(arg0, u8 *, 0x14D) = 0;
        M2C_FIELD(arg0, u32 *, 0) |= 4;
    case 1:
        updateMotionSequence(arg0, M2C_FIELD(arg0, u32 *, 0x190), M2C_FIELD(arg0, u32 *, 0x194), 0x200);
        if (M2C_FIELD(arg0, u8 *, 8) == 0x45 || M2C_FIELD(arg0, u8 *, 8) == 0x4F) {
            cnt = M2C_FIELD(arg0, u8 *, 0x14D);
            tgt = 0x1D;
        } else {
            cnt = M2C_FIELD(arg0, u8 *, 0x14D);
            tgt = 0x0E;
        }
        if (cnt == tgt) {
            M2C_FIELD(arg0, u8 *, 7) = 2;
        }
        break;
    case 2:
        M2C_FIELD(arg0, u8 *, 7) = 3;
        M2C_FIELD(arg0, u8 *, 0x14C) = 8;
        id = M2C_FIELD(arg0, u8 *, 8);
        M2C_FIELD(arg0, u8 *, 0x14D) = 0;
        M2C_FIELD(arg0, u8 *, 0x14E) = 0;
        M2C_FIELD(arg0, s16 *, 0x158) = 0;
        M2C_FIELD(arg0, u8 *, 0x1D3) |= 0x80;
        if (id < 0x10) {
            M2C_FIELD(arg0, s16 *, 0x144) = D_800A264C[id + 0x10];
        } else {
            M2C_FIELD(arg0, s16 *, 0x144) = D_800A264C[id - 0x40];
        }
        M2C_FIELD(arg0, s16 *, 0x148) = 0;
        moveByFacingXZ(arg0, 0);
        M2C_FIELD(arg0, s32 *, 0x3C) = M2C_FIELD(arg0, s32 *, 0x3C) + 0x226;
        M2C_FIELD(arg0, u8 *, 0x106) -= 1;
        M2C_FIELD(arg0, s16 *, 0x44) = M2C_FIELD(arg0, s16 *, 0x118) = M2C_FIELD(arg0, s16 *, 0x38);
        M2C_FIELD(arg0, s16 *, 0x48) = M2C_FIELD(arg0, s16 *, 0x11A) = M2C_FIELD(arg0, s16 *, 0x40);
        M2C_FIELD(arg0, s16 *, 0x46) = (s16)M2C_FIELD(arg0, s32 *, 0x3C);
        M2C_FIELD(arg0, s16 *, 0x158) = 5;
    case 3:
        tick = M2C_FIELD(arg0, s16 *, 0x158);
        M2C_FIELD(arg0, s16 *, 0x158) = tick + 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = M2C_FIELD(arg0, s32 *, 0x3C) + tick * 0x1E;
        M2C_FIELD(arg0, s16 *, 0x1C2) = (s16)scaCheckFloor((u8 *)arg0 + 0x38, 400, 0x8000, 1);
        M2C_FIELD(arg0, u8 *, 0x106) = (u8)(M2C_FIELD(arg0, s32 *, 0x3C) / -0x708);
        M2C_FIELD(arg0, s16 *, 0x44) = M2C_FIELD(arg0, s16 *, 0x118) = M2C_FIELD(arg0, s16 *, 0x38);
        M2C_FIELD(arg0, s16 *, 0x48) = M2C_FIELD(arg0, s16 *, 0x11A) = M2C_FIELD(arg0, s16 *, 0x40);
        M2C_FIELD(arg0, s16 *, 0x46) = (s16)M2C_FIELD(arg0, s32 *, 0x3C);
        Sca_ck_hit((u8 *)arg0 + 0x38, 400, 1 << (M2C_FIELD(arg0, s32 *, 0x3C) / -0x708), 0x8000);
        updateMotionSequence(arg0, M2C_FIELD(arg0, u32 *, 0x190), M2C_FIELD(arg0, u32 *, 0x194), 0x200);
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
        playFootstepSE(1, 4, arg0);
        Room_player_flg[0] |= 4;
    case 5:
        M2C_FIELD(arg0, u8 *, 0x106) = (u8)(M2C_FIELD(arg0, s32 *, 0x3C) / -0x708);
        res = updateMotionSequence(arg0, M2C_FIELD(arg0, u32 *, 0x190), M2C_FIELD(arg0, u32 *, 0x194), 0x200);
        M2C_FIELD(arg0, u8 *, 7) = M2C_FIELD(arg0, u8 *, 7) + (u8)res;
        break;
    case 6:
        if (((gGameStatusFlags & 0x10000000) == 0) || (arg0 != gEnemy1Ptr)) {
            if (M2C_FIELD(arg0, u8 *, 5) == 0x17) {
                next_state = (M2C_FIELD(arg0, u8 *, 5) = 4);
            } else {
                next_state = (M2C_FIELD(arg0, u8 *, 5) = 5);
            }
            M2C_FIELD(arg0, u8 *, 5) = next_state;
        } else {
            M2C_FIELD(arg0, u8 *, 5) = 0;
        }
        M2C_FIELD(arg0, u8 *, 6) = 0;
        M2C_FIELD(arg0, u8 *, 7) = 0;
        break;
    }
}
