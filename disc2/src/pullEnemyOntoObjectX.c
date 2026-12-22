/* identical to func_80038664 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    int X;
    int Y;
    int Z;
    unsigned char pad[4];
    short Ofs_x;
    short Ofs_z;
} AT_DATA;

typedef struct {
    unsigned char pad[0x38];
    int Pos_x;
    unsigned char pad2[0x84 - 0x3C];
    AT_DATA Atd[1];
    unsigned char pad3[0x1E4 - 0x84 - 0x14];
    void *pOn_om;
} ENEMY_WORK;

void *findObjectUnderEnemy(void *, void *);

/**
 * Pulls the enemy back onto the top surface of the object it is standing on along the X axis.
 * When the enemy has stepped past the object's X edge, snaps its position to the nearest edge
 * and updates which object is beneath it.
 */
void pullEnemyOntoObjectX(ENEMY_WORK *enemy, AT_DATA *objectAtd, int xOffset, int halfWidth) {
    int prevPosX;
    AT_DATA *enemyAtd;

    enemyAtd = enemy->Atd;
    prevPosX = enemy->Pos_x;
    enemy->Pos_x = (objectAtd->X - enemyAtd->Ofs_x) + ((xOffset < 0) ? halfWidth : -halfWidth);
    enemyAtd->X += enemy->Pos_x - prevPosX;
    enemy->pOn_om = findObjectUnderEnemy(enemy, enemyAtd);
}
