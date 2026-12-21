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

void *findRoomObjectAtPosition(void *, void *);

/**
 * Pulls an enemy back onto the top of the room object it is standing on along the X axis: it
 * recomputes the enemy's X from the object's X minus the enemy box offset, shifted by the half width
 * toward the side the enemy came from, applies the same delta to the enemy attack box, and refreshes
 * the object the enemy stands on.
 */
void omaPullCorrectionX(ENEMY_WORK *pEnemy, AT_DATA *pObjAt, int X2, int W) {
    int oldPosX;
    AT_DATA *pEnemyAt;

    pEnemyAt = pEnemy->Atd;
    oldPosX = pEnemy->Pos_x;
    pEnemy->Pos_x = (pObjAt->X - pEnemyAt->Ofs_x) + ((X2 < 0) ? W : -W);
    pEnemyAt->X += pEnemy->Pos_x - oldPosX;
    pEnemy->pOn_om = findRoomObjectAtPosition(pEnemy, pEnemyAt);
}
