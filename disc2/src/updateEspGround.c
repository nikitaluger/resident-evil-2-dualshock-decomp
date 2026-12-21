/* identical to updateEspGround in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char pad04[0x10];
    unsigned char *unk14;
    short unk18;
    unsigned char pad1A[2];
    unsigned char unk1C;
    unsigned char pad1D[0x17];
    short Pos_x;
    short Pos_y;
    short Pos_z;
    unsigned short unk3A;
} ESP_WORK;

extern ESP_WORK *gEspWork;
extern s32 gScaCollisionFlg;
extern void (*gEspRoutineTable[])(void *);
extern unsigned char gIdentityMatrix[];

extern s32 spawnEsp(s32, s32, void *, void *);
extern s32 scaCheckCollision(s32 *, s32, s32, s32);
extern s32 getGroundHeight(short, short);

/* Checks ESP ground height and collision, spawning ESP on the floor or transitioning routines based on collision results. */ void updateEspGround(void) {
    s32 pos[3];
    s32 groundY;
    ESP_WORK *pWork;
    ESP_WORK * pOwn;
    ESP_WORK *qEsp;
    s32 idx;

    groundY = getGroundHeight(gEspWork->Pos_x, gEspWork->Pos_z);
    if ((groundY != 0) && (groundY < gEspWork->Pos_y)) {
        spawnEsp(gEspWork->unk3A | 0x1A010000, 0, &gIdentityMatrix, &gEspWork->Pos_x);
        pOwn = gEspWork;
        pOwn->Routine1 = 0;
        pOwn->Routine0 = 0;
        qEsp = gEspWork;
        pOwn->unk18 = 0;
        if (qEsp->unk1C == 0x1D) {
            gEspRoutineTable[qEsp->unk02](qEsp);
        }
        return;
    }

    pos[0] = gEspWork->Pos_x;
    pos[1] = gEspWork->Pos_y;
    pos[2] = gEspWork->Pos_z;
    groundY = scaCheckCollision(pos, 2, 0x2000, 0);
    if (groundY < pos[1]) {
        gEspRoutineTable[gEspWork->unk02]((void *)groundY);
        return;
    }
    if (gScaCollisionFlg != 0) {
        pWork = gEspWork;
        if ((void *)groundY != pWork->unk14) {
            idx = pWork->unk02;
        } else {
            idx = pWork->unk03;
        }
        gEspRoutineTable[idx]((void *)groundY);
        return;
    }
    gEspWork->unk14 = (unsigned char *)groundY;
}
