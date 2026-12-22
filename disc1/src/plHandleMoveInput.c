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
 * Handles player movement input while standing or walking. Updates the player's
 * life-state tier, selects walk/run motion from held buttons, applies turning,
 * checks ledge climb or step movement, and triggers weapon-ready motion.
 */
void plHandleMoveInput(void *player, u32 padButtons, u32 padTrig) {
    s32 prevLifeState;
    s8 *lifeStatePtr = (s8 *)player + 0x151;
    s32 life;
    s32 turnSpeed;
    s32 ledgeResult;
    u8 turnSpeedTable[3] = { 0x50, 0x30, 0x20 };

    if ((M2C_FIELD(player, u8 *, 6) == 0) || (M2C_FIELD(player, u8 *, 0x14D) == 0)) {
        life = M2C_FIELD(player, s16 *, 0x156);
        prevLifeState = *lifeStatePtr;
        *lifeStatePtr = 0;
        if (life < 0x65) {
            *lifeStatePtr = 1;
        }
        if (gPlayerPoison != 0) {
            *lifeStatePtr = 1;
        }
        if (life < 0x15) {
            *lifeStatePtr = 2;
        }
        if (prevLifeState != *lifeStatePtr) {
            M2C_FIELD(player, u8 *, 6) = 0;
        }
    }
    if ((padButtons & 0xA) == 0) {
        M2C_FIELD(player, s32 *, 4) = 0x1;
    }
    if ((padButtons & 4) != 0) {
        M2C_FIELD(player, s32 *, 4) = 0x301;
    }
    if ((padButtons & 1) != 0) {
        M2C_FIELD(player, s32 *, 4) = 0x101;
        if ((padButtons & 0x200) != 0) {
            M2C_FIELD(player, s32 *, 4) = 0x201;
        }
    }
    if ((padButtons & 2) != 0) {
        turnSpeed = (s32)turnSpeedTable[M2C_FIELD(player, s8 *, 0x151)] * (s32)*(gPlayerTurnRateMultTbl + Ana_mode);
        M2C_FIELD(player, s16 *, 0x76) = ((gPlayerStickInput != 0) ? turnSpeed / 0x69 : turnSpeed / 0x64) + M2C_FIELD(player, s16 *, 0x76);
    }
    if ((padButtons & 8) != 0) {
        turnSpeed = (s32)turnSpeedTable[M2C_FIELD(player, s8 *, 0x151)] * (s32)*(gPlayerTurnRateMultTbl + Ana_mode);
        M2C_FIELD(player, s16 *, 0x76) = M2C_FIELD(player, s16 *, 0x76) - ((gPlayerStickInput != 0) ? turnSpeed / 0x69 : turnSpeed / 0x64);
    }
    if (((padButtons & 0x80) != 0) || ((padTrig & 0x80) != 0)) {
        if ((M2C_FIELD(player, u16 *, 0x112) & 0x10) != 0) {
            plSetupLedgeClimb(player, 0x1C2, (void *)gStairDataPtr);
            return;
        }
        ledgeResult = plCheckLedgeMove(M2C_FIELD(player, u8 *, 8) + 4);
        if (ledgeResult != 0) {
            return;
        }
        if ((padTrig & 0x80) != 0) {
            gGameStatusFlags[0] |= 0x200000;
        }
    }
    if (((padButtons & 0x100) != 0) && ((M2C_FIELD(player, u16 *, 0x10E) & 0xFFF) != 0)) {
        M2C_FIELD(player, s32 *, 4) = 0x501;
    }
    return;
}
