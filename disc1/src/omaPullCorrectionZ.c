typedef struct {
    unsigned char pad[8];
    int Z;
    unsigned char pad2[6];
    short Ofs_z;
} AT_DATA;

typedef struct {
    unsigned char pad[0x40];
    int Pos_z;
    unsigned char pad2[0x40];
    AT_DATA Atd[1];
    unsigned char pad3[0x1E4 - 0x84 - 0x14];
    void *pOn_om;
} ENEMY_WORK;

void *findRoomObjectAtPosition(void *, void *);

/**
 * Pulls an enemy back onto the top of the room object it is standing on along the Z axis: it
 * recomputes the enemy's Z from the object's Z minus the enemy box offset, shifted by the half depth
 * toward the side the enemy came from, applies the same delta to the enemy attack box, and refreshes
 * the object the enemy stands on.
 */
void omaPullCorrectionZ(ENEMY_WORK *pEnemy, AT_DATA *pObjAt, int Z2, int D) {
    int oldPosZ;
    int Z;
    AT_DATA *pEnemyAt;

    pEnemyAt = pEnemy->Atd;
    oldPosZ = pEnemy->Pos_z;
    Z = pObjAt->Z - pEnemyAt->Ofs_z;
    if (Z2 >= 0) {
        pEnemy->Pos_z = Z - D;
    } else {
        pEnemy->Pos_z = Z + D;
    }
    pEnemyAt->Z += pEnemy->Pos_z - oldPosZ;
    pEnemy->pOn_om = findRoomObjectAtPosition(pEnemy, pEnemyAt);
}
