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

M2C_UNK searchAimTarget(void *arg0, s32 arg1);
void Pl_water(void *arg0);
s32 Rnd();
M2C_UNK espCall(s32 arg0, s16 arg1, void *arg2, s16 *arg3);
M2C_UNK turnTowardPoint(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 updateMotionSequence(void *arg0, u32 arg1, u32 arg2, s32 arg3);
extern u8 gWeaponAimTable[][3];
extern s32 gKeyTrigger;
extern s32 gSystemFlg;
extern s32 gEventFlags;
extern s32 Save_stage_no;

/**
 * Updates the player's aiming/weapon-hold motion state.
 * Initializes the aim motion, spawns underwater splash effects, tracks the current target, and
 * advances or transitions the weapon animation based on input and motion progress.
 */
void updatePlayerAimState(register void *pEm, u32 arg1, u32 arg2, u32 inputFlags) {
    u32 rnd;
    u32 weaponType;
    u32 motionDone;
    s8 *pTarget;
    s8 *pPart;
    s16 espVec[3];

    switch (M2C_FIELD(pEm, u8 *, 7)) {
    case 0:
        M2C_FIELD(pEm, u8 *, 7) = 1;
        M2C_FIELD(pEm, s32 *, 0x14C) = 0x70009;
        M2C_FIELD(pEm, u16 *, 0x154) = (u16)((M2C_FIELD(pEm, u16 *, 0x154) & 0x1FFF) | 0x4000);
        if ((M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF) == 1) {
            if ((Save_stage_no == 0xA0003) || (Save_stage_no == 0x40006)) {
                searchAimTarget(pEm, 0x7530);
            } else {
                searchAimTarget(pEm, 0x1388);
            }
        } else {
            searchAimTarget(pEm, 0);
        }
        M2C_FIELD(pEm, s8 *, 0x16B) = 0;
        M2C_FIELD(pEm, s16 *, 0x144) = 0;
        M2C_FIELD(pEm, u8 *, 0x1C0) |= 0x12;
    case 1:
        if (M2C_FIELD(pEm, s16 *, 0x10C) != 0) {
            if ((M2C_FIELD(pEm, s16 *, 0x10C) < M2C_FIELD(pEm, s16 *, 0x1C2)) && (M2C_FIELD(pEm, u8 *, 0x14D) < 6) && ((M2C_FIELD(pEm, u8 *, 0x14D) & 1) != 0)) {
                Pl_water(pEm);
            }
            pPart = M2C_FIELD(pEm, s8 **, 0x198);
            espVec[0] = 0;
            espVec[1] = 300;
            espVec[2] = 0;
            if ((s32)M2C_FIELD(pEm, s16 *, 0x10C) < (M2C_FIELD(pPart, s32 *, 0x7C4) + 300)) {
                rnd = Rnd();
                espCall((s32)(((u32)rnd * 4 + 0x60C) | 0x1A000000), M2C_FIELD(pEm, s16 *, 0x76), pPart + 0x7AC, espVec);
            }
            pPart = M2C_FIELD(pEm, s8 **, 0x198);
            if ((s32)M2C_FIELD(pEm, s16 *, 0x10C) < (M2C_FIELD(pPart, s32 *, 0x9C8) + 300)) {
                rnd = Rnd();
                espCall((s32)(((u32)rnd * 4 + 0x60C) | 0x1A000000), M2C_FIELD(pEm, s16 *, 0x76), pPart + 0x9B0, espVec);
            }
        }
        if (((gEventFlags & 1) == 0) && ((gSystemFlg & 0x840) != 0x840) && (pTarget = M2C_FIELD(pEm, s8 **, 0x1B4), pTarget != pEm)) {
            if ((M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF) != 0xD) {
                turnTowardPoint(pEm, M2C_FIELD(pTarget, s32 *, 0x84), M2C_FIELD(pTarget, s32 *, 0x8C), 216);
            } else {
                turnTowardPoint(pEm, M2C_FIELD(pTarget, s32 *, 0x84), M2C_FIELD(pTarget, s32 *, 0x8C), 288);
            }
        }
        if (((gKeyTrigger & 0x20) != 0) && (M2C_FIELD(pEm, s8 *, 0x16B) == 0)) {
            searchAimTarget(pEm, 0xBB8);
            M2C_FIELD(pEm, s8 *, 0x16B) = 1;
        }
        if ((inputFlags & 8) != 0) {
            M2C_FIELD(pEm, s16 *, 0x76) = (s16)(M2C_FIELD(pEm, s16 *, 0x76) - 0x20);
        }
        if ((inputFlags & 2) != 0) {
            M2C_FIELD(pEm, s16 *, 0x76) = (s16)(M2C_FIELD(pEm, s16 *, 0x76) + 0x20);
        }
        motionDone = updateMotionSequence(pEm, arg1, arg2, 0x200);
        M2C_FIELD(pEm, u8 *, 7) = M2C_FIELD(pEm, u8 *, 7) + (u8)motionDone;
        weaponType = M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF;
        if ((weaponType != 0xE) && (weaponType != 0x11)) {
            if (((u32)(gWeaponAimTable[weaponType - 1][0] & 0x7F) < M2C_FIELD(pEm, u8 *, 0x14D)) && ((inputFlags & 0x20) != 0)) {
                M2C_FIELD(pEm, s16 *, 6) = 1;
                M2C_FIELD(pEm, u16 *, 0x154) = (u16)((M2C_FIELD(pEm, u16 *, 0x154) & 0x1FFF) | 0x2000);
                return;
            } else if (((u32)(gWeaponAimTable[(M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF) - 1][1] & 0x7F) < M2C_FIELD(pEm, u8 *, 0x14D)) && ((inputFlags & 0x10) != 0)) {
                M2C_FIELD(pEm, s16 *, 6) = 1;
                M2C_FIELD(pEm, u16 *, 0x154) = (u16)((M2C_FIELD(pEm, u16 *, 0x154) & 0x1FFF) | 0x8000);
            }
        }
        return;
    case 2:
        M2C_FIELD(pEm, s16 *, 6) = 1;
        return;
    default:
        return;
    }
}
