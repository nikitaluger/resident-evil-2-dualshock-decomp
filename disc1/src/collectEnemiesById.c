/* Tail view of the global enemy work area: pEnemy[] holds pointers to live
 * enemy work slots and ppEnemy_end is one past the last entry. */
typedef struct {
    void **ppEnemy_end;
    unsigned char pad[0x1ADC];
    void *pEnemy[1];
} EnemyWorkList;

extern EnemyWorkList ppEnemyEnd;

/* Head of an enemy work slot: Be_flg bit 0 marks the slot in use, Id is the
 * enemy kind. */
typedef struct {
    unsigned int Be_flg;
    unsigned char pad[4];
    unsigned char Id;
} EnemyWorkHead;

/* Count the active enemies whose Id matches, skipping pExclude (usually the
 * caller itself). While pOut still has room (maxCount), matching slots are
 * also stored through it. Returns the total number of matches. */
int collectEnemiesById(EnemyWorkHead *pExclude, EnemyWorkHead **pOut, unsigned int Id, unsigned int Max) {
    unsigned int total;
    EnemyWorkHead *pWk;
    void **ppEm;

    total = 0;
    for (ppEm = ppEnemyEnd.pEnemy; ppEm != ppEnemyEnd.ppEnemy_end; ppEm++) {
        pWk = (EnemyWorkHead *) *ppEm;
        if ((pWk->Be_flg & 1) && pWk->Id == Id && pWk != pExclude) {
            total++;
            if (pOut != 0 && Max != 0) {
                *pOut++ = pWk;
                Max--;
            }
        }
    }
    return total;
}
