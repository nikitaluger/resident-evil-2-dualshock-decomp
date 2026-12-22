/* identical to func_80065518 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 Be_flg;
    u8 pad1[0x038 - 0x004];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad2[0x10E - 0x044];
    u16 Type;
    u8 pad3[0x156 - 0x110];
    s16 Life;
    u8 pad4[0x198 - 0x158];
    u32 pSin_parts_ptr;
    u8 pad5[0x1C1 - 0x19C];
    u8 Neck_no;
    u8 pad6[0x1F4 - 0x1C2];
    u32 L_spl;
    s16 Dir_spl;
} ENEMY_WORK;

typedef struct { void *ent[3]; } NEAREST3;

extern NEAREST3 D_80011A38;
extern u8 gGpuWork[];
extern u8 gActorCount;
extern u16 gNearestTargetDirAngle[];
extern void *gNearestEnemy;
extern void *gNearestEnemy1;
extern void *gNearestEnemy2;
extern s16 gNearestEnemyDist;
extern s16 gTargetDistanceThreshold;
extern s16 gNearestEnemy2Dist;

u16 getDirectionAngle(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 scaCheckLine(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u32 isqrt(s32 arg0);

/**
 * Scans active enemies and records the three nearest visible targets to `enemy`.
 * For each visible candidate it stores distance/order, computes facing angles, and marks
 * the target's L_spl/Dir_spl fields for later AI targeting.
 */
void findNearestVisibleEnemies(ENEMY_WORK *enemy) {
    NEAREST3 nearest;
    ENEMY_WORK **enemyPtr;
    s32 dx;
    s32 dz;
    u32 nearestDist0;
    u32 nearestDist1;
    u32 nearestDist2;
    u32 dist;
    u8 *gameWork;
    ENEMY_WORK *candidate;

    nearestDist0 = 0x7FFFFFFF;
    nearestDist1 = 0x7FFFFFFF;
    nearestDist2 = 0x7FFFFFFF;
    nearest = D_80011A38;
    gNearestEnemy = NULL;
    gNearestEnemy1 = NULL;
    gNearestEnemy2 = NULL;
    gameWork = gGpuWork;
    if (gActorCount != 0) {
        enemyPtr = (ENEMY_WORK **)(gameWork + 0x3C34);
        do {
            candidate = *enemyPtr;
            if (!(candidate->Be_flg & 1)) {
                enemyPtr++;
                continue;
            }
            if (candidate->Type & 0xC000) {
                enemyPtr++;
                continue;
            }
            dx = candidate->Pos_x - enemy->Pos_x;
            dz = candidate->Pos_z - enemy->Pos_z;
            dist = isqrt(dx * dx + dz * dz);
            candidate->L_spl = dist;
            if (scaCheckLine((s32)(enemy->pSin_parts_ptr + enemy->Neck_no * 0xAC + 0x5C),
                              (s32)(candidate->pSin_parts_ptr + candidate->Neck_no * 0xAC + 0x5C), 0x2080, 1) == 0
                && candidate->Life >= 0) {
                if (dist < nearestDist0) {
                    nearestDist2 = nearestDist1;
                    nearest.ent[2] = nearest.ent[1];
                    nearestDist1 = nearestDist0;
                    nearest.ent[1] = nearest.ent[0];
                    nearest.ent[0] = candidate;
                    enemyPtr++;
                    nearestDist0 = dist;
                    continue;
                }
                if (dist < nearestDist1) {
                    nearestDist2 = nearestDist1;
                    nearest.ent[2] = nearest.ent[1];
                    nearest.ent[1] = candidate;
                    enemyPtr++;
                    nearestDist1 = dist;
                    continue;
                }
                if (dist < nearestDist2) {
                    nearest.ent[2] = candidate;
                    enemyPtr++;
                    nearestDist2 = dist;
                    continue;
                }
            }
            enemyPtr++;
        } while (enemyPtr != *(ENEMY_WORK ***)(gameWork + 0x214C));

        gNearestEnemyDist = (s16)nearestDist0;
        gTargetDistanceThreshold = (s16)nearestDist1;
        gNearestEnemy2Dist = (s16)nearestDist2;
        gNearestEnemy = nearest.ent[0];
        gNearestEnemy1 = nearest.ent[1];
        gNearestEnemy2 = nearest.ent[2];

        if (nearest.ent[0] != NULL) {
            gNearestTargetDirAngle[0] = getDirectionAngle(enemy->Pos_x, enemy->Pos_z,
                                          ((ENEMY_WORK *)nearest.ent[0])->Pos_x,
                                          ((ENEMY_WORK *)nearest.ent[0])->Pos_z);
            ((ENEMY_WORK *)nearest.ent[0])->L_spl |= 0x40000000;
            ((ENEMY_WORK *)nearest.ent[0])->Dir_spl = (gNearestTargetDirAngle[0] + 0x800) & 0xFFF;
        }
        if (nearest.ent[1] != NULL) {
            gNearestTargetDirAngle[1] = getDirectionAngle(enemy->Pos_x, enemy->Pos_z,
                                          ((ENEMY_WORK *)nearest.ent[1])->Pos_x,
                                          ((ENEMY_WORK *)nearest.ent[1])->Pos_z);
            ((ENEMY_WORK *)nearest.ent[1])->L_spl |= 0x80000000;
            ((ENEMY_WORK *)nearest.ent[1])->Dir_spl = (gNearestTargetDirAngle[1] + 0x800) & 0xFFF;
        }
        if (nearest.ent[2] != NULL) {
            gNearestTargetDirAngle[2] = getDirectionAngle(enemy->Pos_x, enemy->Pos_z,
                                          ((ENEMY_WORK *)nearest.ent[2])->Pos_x,
                                          ((ENEMY_WORK *)nearest.ent[2])->Pos_z);
            ((ENEMY_WORK *)nearest.ent[2])->L_spl |= 0xC0000000;
            ((ENEMY_WORK *)nearest.ent[2])->Dir_spl = (gNearestTargetDirAngle[2] + 0x800) & 0xFFF;
        }
    }
}
