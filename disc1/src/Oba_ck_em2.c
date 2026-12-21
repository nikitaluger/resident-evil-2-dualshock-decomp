s32 resolveActorBoxCollision(void *, void *);
void calcAtdWorldPos(void *, void *);

extern void **ppEnemyEnd;
extern void *pEnemy[];

/**
 * Actor-vs-enemy hit check (oracle Oba_ck_em2): recomputes the actor's attack
 * box world positions, clears At_em_no, then walks the global enemy list and
 * resolves this actor against every active enemy's boxes. Each overlapping
 * enemy slot is recorded in At_em_flg (bit 15 = slot 0), and the resolver sets
 * At_em_no to the work number of the enemy that last pushed the actor.
 */
void Oba_ck_em2(EnemyHitWork *pEm) {
    void **pSlot;
    void *pOther;
    s16 hitMask;
    u32 bit;

    calcAtdWorldPos(pEm, &pEm->posX);
    pEm->atEmNo = 0xFF;
    bit = 0x8000;
    hitMask = 0;
    for (pSlot = pEnemy; pSlot != ppEnemyEnd; pSlot++) {
        pOther = *pSlot;
        if (pEm != pOther && (*(u32 *)pOther & 1) && resolveActorBoxCollision(pOther, pEm) != 0) {
            hitMask |= bit;
        }
        bit >>= 1;
    }
    pEm->atEmFlg = hitMask;
}
