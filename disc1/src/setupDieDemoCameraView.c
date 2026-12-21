typedef struct {
    u8 pad0[1];
    s8 f1;
    u8 pad2[2];
    s8 f4;
    s8 f5;
    s8 f6;
    s8 f7;
    s8 f8;
    s8 f9;
    u8 fA;
    u8 fB;
    u8 fC;
    u8 padD[3];
    s16 f10;
    s16 f12;
    s16 f14;
    u8 pad16[6];
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
    u8 pad24[2];
    s16 f26;
} DieDemoCameraCut; /* size 0x28 */

typedef struct {
    u8 pad0[0x2C];
    DieDemoCameraCut *cuts;
} RoomCutTable;

typedef struct {
    u8 pad0[0x5C];
    s32 posX;
    s32 posY;
    s32 posZ;
} PlayerPosWork;

extern RoomCutTable *gCurrentRoom;
extern PlayerPosWork *pPartsWork;
extern s16 gCutNo;
extern s32 dieDemo[];
extern s32 D_8019388C;

/**
 * Sets up the death-demo camera cut for the current cut number from the
 * player's position and die-demo state, initializing the cut's camera fields.
 */
void setupDieDemoCameraView(void) {
    DieDemoCameraCut *cut;
    PlayerPosWork *player;
    s32 posZ;
    s32 targetZ;

    cut = &gCurrentRoom->cuts[gCutNo];
    player = pPartsWork;

    cut->f1C = dieDemo[0x73] + 0x1F4;
    do { cut->f1E = *(s32 *)0x8019388C + 0xBB8;
    targetZ = dieDemo[0x75];
    cut->fA = 0x84;
    cut->fB = 0x84;
    cut->fC = 0x84;
    cut->f26 = 0x1F40;
    cut->f20 = targetZ + 0x1F4;
    cut->f10 = player->posX;
    cut->f12 = player->posY - 0x12C;
    posZ = player->posZ; } while (0);
    cut->f4 = 0x78;
    cut->f5 = 0x78;
    cut->f6 = 0x78;
    cut->f22 = 0xFA0;
    cut->f1 = 0;
    cut->f7 = 0;
    cut->f8 = 0;
    cut->f9 = 0;
    cut->f14 = posZ;
}
