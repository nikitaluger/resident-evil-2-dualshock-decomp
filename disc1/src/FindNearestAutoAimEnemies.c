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
extern u8 gGame[];
extern u8 gEnemyNum;
extern u16 Gat_angle[];
extern void *gNearEnemies;
extern void *pNearEnemy1;
extern void *gNearEnemySlot2;
extern s16 gNearEnemyDist;
extern s16 gNearEnemyDist1;
extern s16 gNearEnemyDist2;

u16 getDirectionAngle(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 scaCheckLine(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u32 SquareRoot0(s32 arg0);

/**
 * Finds up to three nearest visible living enemies to the player for auto-aim, stores their
 * pointers/distances/aim angles, and marks each target with a distance-rank flag.
 */
void FindNearestAutoAimEnemies(ENEMY_WORK *arg0) {
    NEAREST3 near;
    ENEMY_WORK **ppEm;
    s32 x;
    s32 z;
    u32 L0max;
    u32 L1max;
    u32 L2max;
    u32 Dist;
    u8 *pG;
    ENEMY_WORK *pAem;

    L0max = 0x7FFFFFFF;
    L1max = 0x7FFFFFFF;
    L2max = 0x7FFFFFFF;
    near = D_80011A38;
    gNearEnemies = NULL;
    pNearEnemy1 = NULL;
    gNearEnemySlot2 = NULL;
    pG = gGame;
    if (gEnemyNum != 0) {
        ppEm = (ENEMY_WORK **)(pG + 0x3C34);
        do {
            pAem = *ppEm;
            if (!(pAem->Be_flg & 1)) {
                ppEm++;
                continue;
            }
            if (pAem->Type & 0xC000) {
                ppEm++;
                continue;
            }
            x = pAem->Pos_x - arg0->Pos_x;
            z = pAem->Pos_z - arg0->Pos_z;
            Dist = SquareRoot0(x * x + z * z);
            pAem->L_spl = Dist;
            if (scaCheckLine((s32)(arg0->pSin_parts_ptr + arg0->Neck_no * 0xAC + 0x5C),
                              (s32)(pAem->pSin_parts_ptr + pAem->Neck_no * 0xAC + 0x5C), 0x2080, 1) == 0
                && pAem->Life >= 0) {
                if (Dist < L0max) {
                    L2max = L1max;
                    near.ent[2] = near.ent[1];
                    L1max = L0max;
                    near.ent[1] = near.ent[0];
                    near.ent[0] = pAem;
                    ppEm++;
                    L0max = Dist;
                    continue;
                }
                if (Dist < L1max) {
                    L2max = L1max;
                    near.ent[2] = near.ent[1];
                    near.ent[1] = pAem;
                    ppEm++;
                    L1max = Dist;
                    continue;
                }
                if (Dist < L2max) {
                    near.ent[2] = pAem;
                    ppEm++;
                    L2max = Dist;
                    continue;
                }
            }
            ppEm++;
        } while (ppEm != *(ENEMY_WORK ***)(pG + 0x214C));

        gNearEnemyDist = (s16)L0max;
        gNearEnemyDist1 = (s16)L1max;
        gNearEnemyDist2 = (s16)L2max;
        gNearEnemies = near.ent[0];
        pNearEnemy1 = near.ent[1];
        gNearEnemySlot2 = near.ent[2];

        if (near.ent[0] != NULL) {
            Gat_angle[0] = getDirectionAngle(arg0->Pos_x, arg0->Pos_z,
                                          ((ENEMY_WORK *)near.ent[0])->Pos_x,
                                          ((ENEMY_WORK *)near.ent[0])->Pos_z);
            ((ENEMY_WORK *)near.ent[0])->L_spl |= 0x40000000;
            ((ENEMY_WORK *)near.ent[0])->Dir_spl = (Gat_angle[0] + 0x800) & 0xFFF;
        }
        if (near.ent[1] != NULL) {
            Gat_angle[1] = getDirectionAngle(arg0->Pos_x, arg0->Pos_z,
                                          ((ENEMY_WORK *)near.ent[1])->Pos_x,
                                          ((ENEMY_WORK *)near.ent[1])->Pos_z);
            ((ENEMY_WORK *)near.ent[1])->L_spl |= 0x80000000;
            ((ENEMY_WORK *)near.ent[1])->Dir_spl = (Gat_angle[1] + 0x800) & 0xFFF;
        }
        if (near.ent[2] != NULL) {
            Gat_angle[2] = getDirectionAngle(arg0->Pos_x, arg0->Pos_z,
                                          ((ENEMY_WORK *)near.ent[2])->Pos_x,
                                          ((ENEMY_WORK *)near.ent[2])->Pos_z);
            ((ENEMY_WORK *)near.ent[2])->L_spl |= 0xC0000000;
            ((ENEMY_WORK *)near.ent[2])->Dir_spl = (Gat_angle[2] + 0x800) & 0xFFF;
        }
    }
}
