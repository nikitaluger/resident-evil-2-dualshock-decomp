/* identical to updateEspAirMotion in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char pad04[4];
    unsigned char Add_x;
    unsigned char pad09[3];
    short Speed_x;
    unsigned char pad0E[6];
    unsigned char *unk14;
    short Be_flg;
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
extern void (*gEspRoutineTable[])(void);

extern s32 scaCheckCollision(s32 *, s32, s32, s32);
extern s32 getGroundHeight(short, short);

/* Updates ESP projectile motion: checks ground height and collision, halting on the ground or switching routines on collision. */ void updateEspAirMotion(void) {
    s32 pos[3];
    s32 groundY;
    s32 targetY;
    unsigned char nextIdx;
    ESP_WORK *pEspWork;

    groundY = getGroundHeight(gEspWork->Pos_x, gEspWork->Pos_z);
    if ((groundY != 0) && (groundY < gEspWork->Pos_y)) {
        pEspWork = gEspWork;
        pEspWork->Routine0 = 0;
        pEspWork->Be_flg = 0;
    }
    pEspWork = gEspWork;
    if (pEspWork->Speed_x < 0) {
        pEspWork->Add_x = 0;
        pEspWork->Speed_x = 0;
    }
    pEspWork = gEspWork;
    pos[0] = pEspWork->Pos_x;
    pos[1] = pEspWork->Pos_y - 900;
    pos[2] = pEspWork->Pos_z;
    groundY = scaCheckCollision(pos, 2, 0x2000, 0);
    targetY = pos[1] + 900;
    pos[1] = targetY;
    if (groundY < targetY) {
        gEspRoutineTable[gEspWork->unk02]();
        return;
    }
    if (gScaCollisionFlg != 0) {
        nextIdx = (groundY != (s32) gEspWork->unk14) ? gEspWork->unk02 : gEspWork->unk03;
        gEspRoutineTable[nextIdx]();
    }
    gEspWork->unk14 = (unsigned char *) groundY;
}
