/* adapted from similar verified C in plHandleMoveInput in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

extern u16 gPlayerPoison;
extern s8 gPlayerStickInput;
extern s8 Ana_mode;
extern u8 gPlayerTurnRateMultTbl[];
extern s32 gGameStatusFlags[];
extern s32 gStairDataPtr;
s32 plCheckLedgeMove(s32 arg0);
void plSetupLedgeClimb(void *arg0, s32 arg1, void *arg2);

/**
 * Handles player forward-walk movement: updates the health movement tier, selects walk/run motion
 * states from input, applies turn speed, and checks ledge or climb actions.
 */
void plMoveForwardWalk(void *arg0, u32 arg1, u32 arg2) {
    s32 prevLifeTier;
    s8 *pLifeTier = (s8 *)arg0 + 0x151;
    s32 life;
    s32 turnDelta;
    s32 ledgeResult;
    u8 rot_spd_tbl[3] = { 0x38, 0x30, 0x18 };

    if ((M2C_FIELD(arg0, u8 *, 6) == 0) || (M2C_FIELD(arg0, u8 *, 0x14D) == 0)) {
        life = M2C_FIELD(arg0, s16 *, 0x156);
        prevLifeTier = *pLifeTier;
        *pLifeTier = 0;
        if (life < 0x65) {
            *pLifeTier = 1;
        }
        if (gPlayerPoison != 0) {
            *pLifeTier = 1;
        }
        if (life < 0x15) {
            *pLifeTier = 2;
        }
        if (prevLifeTier != *pLifeTier) {
            M2C_FIELD(arg0, u8 *, 6) = 0;
        }
    }

    if ((arg1 & 0x201) != 0x201) {
        M2C_FIELD(arg0, s32 *, 4) = 0x1;
        if ((arg1 & 0xA) != 0) {
            M2C_FIELD(arg0, s32 *, 4) = 0x401;
        }
        if ((arg1 & 4) != 0) {
            M2C_FIELD(arg0, s32 *, 4) = 0x301;
        }
        if ((arg1 & 1) != 0) {
            M2C_FIELD(arg0, s32 *, 4) = 0x101;
        }
        return;
    }

    if (M2C_FIELD(arg0, s16 *, 0x144) >= 0x33) {
        if ((arg1 & 2) != 0) {
            turnDelta = (s32)rot_spd_tbl[M2C_FIELD(arg0, s8 *, 0x151)] * (s32)*(gPlayerTurnRateMultTbl + Ana_mode);
            M2C_FIELD(arg0, s16 *, 0x76) = ((gPlayerStickInput != 0) ? turnDelta / 0x69 : turnDelta / 0x50) + M2C_FIELD(arg0, s16 *, 0x76);
        }
        if ((arg1 & 8) != 0) {
            turnDelta = (s32)rot_spd_tbl[M2C_FIELD(arg0, s8 *, 0x151)] * (s32)*(gPlayerTurnRateMultTbl + Ana_mode);
            M2C_FIELD(arg0, s16 *, 0x76) = M2C_FIELD(arg0, s16 *, 0x76) - ((gPlayerStickInput != 0) ? turnDelta / 0x69 : turnDelta / 0x50);
        }
    }

    if (((arg1 & 0x80) != 0) || ((arg2 & 0x80) != 0)) {
        if ((M2C_FIELD(arg0, u16 *, 0x112) & 0x10) != 0) {
            plSetupLedgeClimb(arg0, 0x1C2, (void *)gStairDataPtr);
            return;
        }
        ledgeResult = plCheckLedgeMove(M2C_FIELD(arg0, u8 *, 8) + 4);
        if (ledgeResult != 0) {
            return;
        }
        if ((arg2 & 0x80) != 0) {
            gGameStatusFlags[0] |= 0x200000;
        }
    }
    if (((arg1 & 0x100) != 0) && ((M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF) != 0)) {
        M2C_FIELD(arg0, s32 *, 4) = 0x501;
    }
    return;
}
