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

extern GLOBAL gObjectModelWork;

/**
 * Finds the first active room object model whose bounding box contains the
 * given position: the X/Z extents are the object's width/depth plus the
 * actor's radius, and the Y extent is the sum of the two heights.  Returns the
 * object model, or NULL when nothing overlaps.
 */
OM_WORK *findCollidingRoomObject(VECTOR *pos, ENEMY_WORK *enemy) {
    unsigned int rangeX;
    unsigned int rangeY;
    unsigned int rangeZ;
    unsigned int actorRadius;
    unsigned int modelX;
    unsigned int modelZ;
    OM_WORK *model;
    int dy;
    int dx;
    AT_DATA *hitBox;

    if ((enemy->Be_flg & 0x40) != 0) {
        return 0;
    }
    hitBox = enemy->Atd;
    actorRadius = hitBox->W;
    for (model = gObjectModelWork.Ob_model; model < gObjectModelWork.pObj_work_end; model++) {
        if ((model->Be_flg & 2) != 0) {
            continue;
        }
        modelX = model->Atd[0].X;
        dy = modelX - pos->vy;
        rangeY = (unsigned int) hitBox->At_h + model->Atd[0].At_h;
        if ((unsigned int) (dy + rangeY) >= (unsigned int) (rangeY * 2)) {
            continue;
        }
        dx = modelX - pos->vx;
        modelZ = model->Atd[0].Z - pos->vz;
        rangeX = actorRadius + model->Atd[0].W;
        rangeZ = actorRadius + model->Atd[0].D;
        if (((unsigned int) (dx + rangeX) < (unsigned int) (rangeX * 2)) && ((unsigned int) (modelZ + rangeZ) < (unsigned int) (rangeZ * 2))) {
            return model;
        }
    }
    return 0;
}
