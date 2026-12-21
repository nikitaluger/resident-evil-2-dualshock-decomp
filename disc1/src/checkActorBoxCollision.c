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

s32 resolveActorBoxCollision();
s32 calcAtdWorldPos();
extern s32 ppEnemyEnd;
extern s32 *pEnemy;

/**
 * Recomputes pActor's attack-box world positions from its position, clears the attacker recorded on
 * it, then for every enabled enemy work other than itself resolves the box collision (which pushes
 * them apart and records the hit).
 */
void checkActorBoxCollision(void *pActor) {
    s32 **ppEnemy;
    s32 *pOther;

    calcAtdWorldPos(pActor, pActor + 0x38);
    M2C_FIELD(pActor, u8 *, 0xD) = 0xFF;
    ppEnemy = &pEnemy;
    if (ppEnemyEnd != &pEnemy) {
        do {
            pOther = *ppEnemy;
            if ((pActor != pOther) && (*pOther & 1)) {
                resolveActorBoxCollision(pOther, pActor);
            }
            ppEnemy++;
        } while (ppEnemy != ppEnemyEnd);
    }
}


