typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad00[0x18];
    MATRIX M;
    u8 pad38[0x10];
    MATRIX Workm;
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    u8 pad6E[0x2A];
    s16 Free[10];
} PARTS_W;

typedef struct tagENEMY_WORK ENEMY_WORK;

struct tagENEMY_WORK {
    u8 pad00[0x198];
    PARTS_W *pSin_parts_ptr;
    u8 pad19C[0x18];
    ENEMY_WORK *pEnemy_ptr;
    u8 pad1B8[8];
    u8 Neck_flg;
    u8 Neck_no;
};

void func_8001820C(VECTOR *arg0, VECTOR *arg1, SVECTOR *arg2, s32 arg3);
void RotMatrix(SVECTOR *arg0, MATRIX *arg1);

/**
 * Aims one enemy neck part's yaw toward the neck of the enemy it is tracking: computes the target
 * rotation, clamps the turn step against the part's limit, updates the neck free-work rotation and
 * shifts Cdir_y by it to rebuild the part rotation matrix. Sibling of updateEnemyNeckAim, which
 * handles the pitch/z-axis side.
 */
void updateEnemyNeckAimYaw(ENEMY_WORK *pPm, s16 Cdir_y) {
    u32 Own_neck_no;
    u32 Enemy_neck_no;
    u16 Body_dir_y;
    PARTS_W *pEn_parts;
    PARTS_W *pEn_p;
    s16 Vel;
    PARTS_W *pOwn_parts;
    PARTS_W *pOwn_p;
    u32 Ang_dif;
    s16 Free_dif;
    u32 Free_dif12;
    u32 Spd_lim;
    ENEMY_WORK *pNeck_enemy;
    s16 Dir_sum;
    SVECTOR Neck_rot;
    VECTOR Neck_tgt;

    if ((pPm->Neck_flg & 1) == 0) {
        Own_neck_no = pPm->Neck_no;
        pOwn_parts = pPm->pSin_parts_ptr;
        pOwn_p = &pOwn_parts[Own_neck_no];
        pNeck_enemy = pPm->pEnemy_ptr;
        Enemy_neck_no = pNeck_enemy->Neck_no;
        Body_dir_y = pOwn_parts->Cdir_y;
        pEn_parts = pNeck_enemy->pSin_parts_ptr;
        pEn_p = &pEn_parts[Enemy_neck_no];
        Neck_tgt = *(VECTOR *)pEn_p->Workm.t;
        Dir_sum = Cdir_y + Body_dir_y;
        func_8001820C((VECTOR *)pOwn_p->Workm.t, &Neck_tgt, &Neck_rot, Dir_sum);
        if ((pPm->Neck_flg & 2) != 0) {
            Neck_rot.vy = Cdir_y + pOwn_p->Cdir_y + Body_dir_y;
        }
        if (pPm == pNeck_enemy) {
            Neck_rot.vy = Cdir_y + pOwn_p->Cdir_y + Body_dir_y;
            Neck_rot.vz = 0;
        }
        Spd_lim = (u16)pOwn_p->Free[2];
        Vel = pOwn_p->Free[4];
        if ((pPm->Neck_flg & 0x80) != 0) {
            Spd_lim = (u8)pOwn_p->Free[6];
        }
        Ang_dif = (Neck_rot.vy - Cdir_y) - (s16)Body_dir_y;
        if ((s32)((Ang_dif + Vel) & 0xFFF) > Vel * 2) {
            if ((Ang_dif & 0x800) == 0) {
                Neck_rot.vy = Vel + Dir_sum;
            } else {
                Neck_rot.vy = Dir_sum - Vel;
            }
        }
        Free_dif = Spd_lim + ((u16)Neck_rot.vy - ((Cdir_y + (u16)pOwn_p->Cdir_y + Body_dir_y) + (u16)pOwn_p->Free[0]));
        Vel = pOwn_p->Free[0] - Spd_lim;
        Free_dif12 = Free_dif & 0xFFF;
        pOwn_p->Free[0] = Vel;
        if ((Free_dif & 0x800) == 0) {
            pOwn_p->Free[0] = Vel + Spd_lim * 2;
        }
        if ((s32)Free_dif12 < (s32)(Spd_lim << 0x10) >> 0xF) {
            pOwn_p->Free[0] = Neck_rot.vy - (Cdir_y + pOwn_p->Cdir_y + Body_dir_y);
        }
        pOwn_p->Cdir_y += pOwn_p->Free[0];
        RotMatrix((SVECTOR *)&pOwn_p->Cdir_x, &pOwn_p->M);
        pOwn_p->Cdir_y = pOwn_p->Cdir_y - pOwn_p->Free[0];
    }
}
