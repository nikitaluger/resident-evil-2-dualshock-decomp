/* identical to func_800558B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char pad[0x38];
    int Pos_x;
    int Pos_y;
    int Pos_z;
    unsigned char pad2[0x24];
    int wm0;
    int wm1;
    int wm2;
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    unsigned char pad4[6];
    void *pSuper;
} WORK;

extern unsigned char gIdentityMatrix;

/**
 * Sets an actor's position from its work-matrix origin, points its super matrix at the identity matrix,
 * and loads XYZ direction from the script stream (advancing it by 8 bytes).
 */
int setupSceSuperDir(SCE_TASK *task) {
    int dirX;
    int dirY;
    int dirZ;
    WORK *actor;
    unsigned char *data;
    int wmX;
    int wmY;
    int wmZ;

    actor = (WORK *) task->pWork;
    data = task->Data;
    wmX = actor->wm0;
    wmY = actor->wm1;
    wmZ = actor->wm2;
    actor->pSuper = (void *) &gIdentityMatrix;
    actor->Pos_x = wmX;
    actor->Pos_y = wmY;
    actor->Pos_z = wmZ;
    dirY = *(short *) (data + 4);
    dirZ = *(short *) (data + 6);
    dirX = *(short *) (data + 2);
    actor->Cdir_x = dirX;
    actor->Cdir_y = dirY;
    actor->Cdir_z = dirZ;
    task->Data = data + 8;
    return 1;
}
