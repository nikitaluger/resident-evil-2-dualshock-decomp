typedef struct {
    int vx;
    int vy;
    int vz;
} VECTOR;

typedef struct {
    int X;
    int Y;
    int Z;
    unsigned short W;
    unsigned short D;
    short Ofs_x;
    short Ofs_z;
    unsigned char pad14[6];
    unsigned short At_h;
} AT_DATA;

typedef struct {
    unsigned int Be_flg;
    unsigned char pad[0x84 - 4];
    AT_DATA Atd[1];
    unsigned char pad2[0x1F8 - 0x84 - 0x1C];
} OM_WORK;

typedef struct {
    OM_WORK Ob_model[32];
    OM_WORK *pObj_work_end;
} GLOBAL;

typedef struct {
    unsigned int Be_flg;
    unsigned char pad[0x84 - 4];
    AT_DATA Atd[1];
} ENEMY_WORK;

extern GLOBAL gRoomObjects;

/**
 * Returns the first active room object whose Atd bounds overlap the given position against the enemy's
 * attack size, or NULL if the enemy is disabled or no object collides.
 */
OM_WORK *findCollidingRoomObject(VECTOR *pos, ENEMY_WORK *enemy) {
    unsigned int W;
    unsigned int H;
    unsigned int D;
    unsigned int R;
    unsigned int X;
    unsigned int Z;
    OM_WORK *obj;
    int dy;
    int dx;
    AT_DATA *enemyAtd;

    if ((enemy->Be_flg & 0x40) != 0) {
        return 0;
    }
    enemyAtd = enemy->Atd;
    R = enemyAtd->W;
    for (obj = gRoomObjects.Ob_model; obj < gRoomObjects.pObj_work_end; obj++) {
        if ((obj->Be_flg & 2) != 0) {
            continue;
        }
        X = obj->Atd[0].X;
        dy = X - pos->vy;
        H = (unsigned int) enemyAtd->At_h + obj->Atd[0].At_h;
        if ((unsigned int) (dy + H) >= (unsigned int) (H * 2)) {
            continue;
        }
        dx = X - pos->vx;
        Z = obj->Atd[0].Z - pos->vz;
        W = R + obj->Atd[0].W;
        D = R + obj->Atd[0].D;
        if (((unsigned int) (dx + W) < (unsigned int) (W * 2)) && ((unsigned int) (Z + D) < (unsigned int) (D * 2))) {
            return obj;
        }
    }
    return 0;
}
