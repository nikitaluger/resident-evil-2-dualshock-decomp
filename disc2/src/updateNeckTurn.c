/* identical to updateNeckTurn in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void calcNeckDir(VECTOR *arg0, VECTOR *arg1, SVECTOR *arg2, s32 arg3);

/**
 * Turns an actor's neck toward another actor's neck. It builds the target from the other work's neck
 * part, asks calcNeckDir for the rotation, applies the neck-mode overrides (mirror and self-target
 * cases), then clamps the per-frame angular step by the part's speed limit and writes the resulting
 * angle into the part's free work and through pOutDir. Does nothing once Neck_flg bit 0 is set.
 */
void updateNeckTurn(ENEMY_WORK *pEm, s16 Cdir_y, s16 *pOutDir) {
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

    if ((pEm->Neck_flg & 1) == 0) {
        Own_neck_no = pEm->Neck_no;
        pOwn_parts = pEm->pSin_parts_ptr;
        pOwn_p = &pOwn_parts[Own_neck_no];
        pNeck_enemy = pEm->pEnemy_ptr;
        Enemy_neck_no = pNeck_enemy->Neck_no;
        Body_dir_y = pOwn_parts->Cdir_y;
        pEn_parts = pNeck_enemy->pSin_parts_ptr;
        pEn_p = &pEn_parts[Enemy_neck_no];
        Neck_tgt = *(VECTOR *)pEn_p->Workm.t;
        Dir_sum = Cdir_y + Body_dir_y;
        calcNeckDir((VECTOR *)pOwn_p->Workm.t, &Neck_tgt, &Neck_rot, Dir_sum);
        if ((pEm->Neck_flg & 2) != 0) {
            Neck_rot.vy = Cdir_y + pOwn_p->Cdir_y + Body_dir_y;
        }
        if (pEm == pNeck_enemy) {
            Neck_rot.vy = Cdir_y + pOwn_p->Cdir_y + Body_dir_y;
            Neck_rot.vz = 0;
        }
        Spd_lim = (u16)pOwn_p->Free[2];
        Vel = pOwn_p->Free[4];
        if ((pEm->Neck_flg & 0x80) != 0) {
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
        Free_dif = Spd_lim + ((u16)Neck_rot.vy - ((u16)pOwn_p->Free[0] + (Cdir_y + (u16)pOwn_p->Cdir_y + Body_dir_y)));
        Vel = pOwn_p->Free[0] - Spd_lim;
        Free_dif12 = Free_dif & 0xFFF;
        pOwn_p->Free[0] = Vel;
        if ((Free_dif & 0x800) == 0) {
            pOwn_p->Free[0] = Vel + Spd_lim * 2;
        }
        if ((s32)Free_dif12 < (s32)(Spd_lim << 0x10) >> 0xF) {
            pOwn_p->Free[0] = Neck_rot.vy - (Cdir_y + pOwn_p->Cdir_y + Body_dir_y);
        }
        *pOutDir = pOwn_p->Free[0];
    }
}
