/* identical to Pl_neck in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern u8 gNeckTargetTimer;
extern s32 gEnemyPtrRange;
extern s32 gGameStatusFlag;
extern u8 gActorCount;
extern void *g_pEnemy;

/**
 * Periodic neck-aim target search: every 45 frames it walks the enemy actor list and keeps the nearest
 * actor that is enabled, alive, in line of sight from both necks and within viewAngle of the player's
 * facing. Actors whose type word has bit 0x2000 set are only a fallback. The winner is stored at
 * pEm+0x1B8, or pEm itself when nothing is found.
 */
void plUpdateNeckTarget(void *pEm, u32 maxDist, s16 viewAngle) {
    u32 dist;
    u32 bestPrimaryDist;
    u32 bestFallbackDist;
    u8 timer;
    void **ppActor;
    void *pActor;
    void *pBestFallback;
    void *pBestPrimary;

    pBestPrimary = NULL;
    bestFallbackDist = 0x7FFFFFFF;
    pBestFallback = NULL;
    if (!(M2C_FIELD(pEm, u8 *, 0x1C0) & 1) && (timer = gNeckTargetTimer, gNeckTargetTimer = timer + 0xFF, (timer == 0))) {
        gNeckTargetTimer = 0x2D;
        bestPrimaryDist = maxDist;
        if ((gActorCount != 0) || (gGameStatusFlag & 0x10000000)) {
            ppActor = &g_pEnemy;
            do {
                pActor = *ppActor;
                if ((M2C_FIELD(pActor, s32 *, 0) & 1) && !(M2C_FIELD(pActor, u16 *, 0x10E) & 0xC000)) {
                    dist = M2C_FIELD(pActor, u32 *, 0x1F0);
                    if ((scaCheckLine(M2C_FIELD(pEm, s32 *, 0x198) + (M2C_FIELD(pEm, u8 *, 0x1C1) * 0xAC) + 0x5C, M2C_FIELD(pActor, s32 *, 0x198) + (M2C_FIELD(pActor, u8 *, 0x1C1) * 0xAC) + 0x5C, 0x2080, 1) == 0) && (getTurnDirection(pEm, M2C_FIELD(pActor, s32 *, 0x38), M2C_FIELD(pActor, s32 *, 0x40), viewAngle) == 0)) {
                        if (!(M2C_FIELD(pActor, u16 *, 0x10E) & 0x2000)) {
                            if (dist < bestPrimaryDist) {
                                bestPrimaryDist = dist;
                                pBestPrimary = pActor;
                            }
                        } else if (dist < bestFallbackDist) {
                            bestFallbackDist = dist;
                            pBestFallback = pActor;
                        }
                    }
                }
                { void **old, **sum; s32 add; do { do { do { do { old = ppActor; } while (0); } while (0); } while (0); } while (0);add = 1;sum = old + add;do { do { ppActor = sum; } while (0); } while (0); }
            } while (ppActor != gEnemyPtrRange);
            if (pBestPrimary != NULL) {
                M2C_FIELD(pEm, M2C_UNK **, 0x1B8) = pBestPrimary;
                return;
            }
            if (pBestFallback != NULL) {
                M2C_FIELD(pEm, M2C_UNK **, 0x1B8) = pBestFallback;
                return;
            }
            goto block_19;
        }
block_19:
        M2C_FIELD(pEm, M2C_UNK **, 0x1B8) = pEm;
    }
}
