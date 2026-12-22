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
extern u32 gGameStatusFlags[];
extern s32 gStairDataPtr;
s32 plCheckLedgeMove(s32 arg0);
void plSetupLedgeClimb(void *arg0, s32 arg1, void *arg2);

/**
 * Handles the player's walk movement state: updates the health-based movement tier, transitions to
 * idle/turn/backward/run states from input, applies turning while walking, and checks ledge climb
 * or action transitions.
 */
void plMoveWalk(void *player, u32 padHeld, u32 padTrig) {
    s32 prevLifeTier;
    s8 *pLifeTier = (s8 *)player + 0x151;
    s32 life;
    s32 ledgeResult;
    u32 *pStatusFlags;
    s32 turnDelta;
    u8 walkSpd[3] = { 0x28, 0x20, 0x10 };

    if ((M2C_FIELD(player, u8 *, 6) == 0) || (M2C_FIELD(player, u8 *, 0x14D) == 0)) {
        life = M2C_FIELD(player, s16 *, 0x156);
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
            M2C_FIELD(player, u8 *, 6) = 0;
        }
    }
    if ((padHeld & 1) == 0) {
        M2C_FIELD(player, s32 *, 4) = 0x1;
        if ((padHeld & 0xA) != 0) {
            M2C_FIELD(player, s32 *, 4) = 0x401;
        }
        if ((padHeld & 4) == 0) {
            return;
        }
        M2C_FIELD(player, s32 *, 4) = 0x301;
        return;
    }
    if ((padHeld & 2) != 0) {
        turnDelta = (s32)walkSpd[M2C_FIELD(player, s8 *, 0x151)] * (s32)*(gPlayerTurnRateMultTbl + Ana_mode);
        M2C_FIELD(player, s16 *, 0x76) = ((gPlayerStickInput != 0) ? turnDelta / 0x69 : turnDelta / 0x5A) + M2C_FIELD(player, s16 *, 0x76);
    }
    if ((padHeld & 8) != 0) {
        turnDelta = (s32)walkSpd[M2C_FIELD(player, s8 *, 0x151)] * (s32)*(gPlayerTurnRateMultTbl + Ana_mode);
        M2C_FIELD(player, s16 *, 0x76) = M2C_FIELD(player, s16 *, 0x76) - ((gPlayerStickInput != 0) ? turnDelta / 0x69 : turnDelta / 0x5A);
    }
    if ((padHeld & 0x200) != 0) {
        M2C_FIELD(player, s32 *, 4) = 0x201;
    }
    pStatusFlags = gGameStatusFlags;
    if ((*pStatusFlags & 0x2000) != 0) {
        M2C_FIELD(player, s32 *, 4) = 0xA01;
    }
    if (((padHeld & 0x80) != 0) || ((padTrig & 0x80) != 0)) {
        if ((M2C_FIELD(player, u16 *, 0x112) & 0x10) != 0) {
            plSetupLedgeClimb(player, 0x1C2, (void *)gStairDataPtr);
            return;
        }
        ledgeResult = plCheckLedgeMove(M2C_FIELD(player, u8 *, 8) + 4);
        if (ledgeResult != 0) {
            return;
        }
        if ((padTrig & 0x80) != 0) {
            *pStatusFlags |= 0x200000;
        }
    }
    if (((padHeld & 0x100) != 0) && ((M2C_FIELD(player, u16 *, 0x10E) & 0xFFF) != 0)) {
        M2C_FIELD(player, s32 *, 4) = 0x501;
    }
    return;
}
