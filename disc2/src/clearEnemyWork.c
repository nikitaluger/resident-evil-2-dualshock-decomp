extern u8 gActorCount[];

typedef struct {
    s32 be_flg;
    s32 routine;
} EnemyWorkHeader;

/**
 * Clears an enemy/work slot header and decrements the active actor count.
 */
void clearEnemyWork(void *work) {
    ((EnemyWorkHeader *)work)->be_flg = 0;
    ((EnemyWorkHeader *)work)->routine = 0;
    gActorCount[0] -= 1;
}
