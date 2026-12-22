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

s32 getTurnDirection(void *, s32, s32, s16);           /* extern */
s32 scaCheckLine(s32, s32, M2C_UNK, M2C_UNK);      /* extern */
extern u8 gPlayerNeckSearchTimer;
extern s32 ppEnemyEnd;
extern s32 gGameStatusFlags;
extern u8 gEnemyNum;
extern void *gEnemy1Ptr;

/**
 * Searches the actor pointer list for the nearest eligible actor the player's neck should turn toward:
 * a candidate must be active, not flagged 0xC000, seen along the 0x2080 collision line and within the
 * turn limit. Stores the winner in the player's neck-target pointer at 0x1B8 (normal actors preferred
 * over the 0x2000 ones) or the player itself when none is found, and throttles the search to one pass
 * per 0x2D calls using gPlayerNeckSearchTimer.
 */
void Pl_neck(void *pPlayer, u32 startDist, s16 turnLimit) {
    u32 actorDist;
    u32 bestDist;
    u32 bestTurnDist;
    u8 oldTimer;
    void **pSlot;
    void *pActor;
    void *pBestTurnActor;
    void *pBestActor;

    pBestActor = NULL;
    bestTurnDist = 0x7FFFFFFF;
    pBestTurnActor = NULL;
    if (!(M2C_FIELD(pPlayer, u8 *, 0x1C0) & 1) && (oldTimer = gPlayerNeckSearchTimer, gPlayerNeckSearchTimer = oldTimer + 0xFF, (oldTimer == 0))) {
        gPlayerNeckSearchTimer = 0x2D;
        bestDist = startDist;
        if ((gEnemyNum != 0) || (gGameStatusFlags & 0x10000000)) {
            pSlot = &gEnemy1Ptr;
            do {
                pActor = *pSlot;
                if ((M2C_FIELD(pActor, s32 *, 0) & 1) && !(M2C_FIELD(pActor, u16 *, 0x10E) & 0xC000)) {
                    actorDist = M2C_FIELD(pActor, u32 *, 0x1F0);
                    if ((scaCheckLine(M2C_FIELD(pPlayer, s32 *, 0x198) + (M2C_FIELD(pPlayer, u8 *, 0x1C1) * 0xAC) + 0x5C, M2C_FIELD(pActor, s32 *, 0x198) + (M2C_FIELD(pActor, u8 *, 0x1C1) * 0xAC) + 0x5C, 0x2080, 1) == 0) && (getTurnDirection(pPlayer, M2C_FIELD(pActor, s32 *, 0x38), M2C_FIELD(pActor, s32 *, 0x40), turnLimit) == 0)) {
                        if (!(M2C_FIELD(pActor, u16 *, 0x10E) & 0x2000)) {
                            if (actorDist < bestDist) {
                                bestDist = actorDist;
                                pBestActor = pActor;
                            }
                        } else if (actorDist < bestTurnDist) {
                            bestTurnDist = actorDist;
                            pBestTurnActor = pActor;
                        }
                    }
                }
                { void **old, **sum; s32 add; do { do { do { do { old = pSlot; } while (0); } while (0); } while (0); } while (0);add = 1;sum = old + add;do { do { pSlot = sum; } while (0); } while (0); }
            } while (pSlot != ppEnemyEnd);
            if (pBestActor != NULL) {
                M2C_FIELD(pPlayer, M2C_UNK **, 0x1B8) = pBestActor;
                return;
            }
            if (pBestTurnActor != NULL) {
                M2C_FIELD(pPlayer, M2C_UNK **, 0x1B8) = pBestTurnActor;
                return;
            }
            goto block_19;
        }
block_19:
        M2C_FIELD(pPlayer, M2C_UNK **, 0x1B8) = pPlayer;
    }
}
