/* identical to func_800386D0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void *findObjectUnderEnemy(void *, void *);

/**
 * Pulls the enemy back onto the top surface of the object it is standing on along the Z axis.
 * When the enemy has stepped past the object's Z edge, snaps its position to the nearest edge
 * and updates which object is beneath it.
 */
void pullEnemyOntoObjectZ(ENEMY_WORK *enemy, AT_DATA *objectAtd, int zOffset, int halfDepth) {
    int prevPosZ;
    int edgeZ;
    AT_DATA *enemyAtd;

    enemyAtd = enemy->Atd;
    prevPosZ = enemy->Pos_z;
    edgeZ = objectAtd->Z - enemyAtd->Ofs_z;
    if (zOffset >= 0) {
        enemy->Pos_z = edgeZ - halfDepth;
    } else {
        enemy->Pos_z = edgeZ + halfDepth;
    }
    enemyAtd->Z += enemy->Pos_z - prevPosZ;
    enemy->pOn_om = findObjectUnderEnemy(enemy, enemyAtd);
}
