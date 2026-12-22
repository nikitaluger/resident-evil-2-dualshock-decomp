/* adapted from similar verified C in setupDiedemoCameraFromEnemy in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3_8019070C;

typedef struct {
    s32 unk;
    Vec3_8019070C eye;
    Vec3_8019070C tgt;
} Work_8019070C;

typedef struct Cut_8019070C {
    s32 cnt;
    s32 dec;
    u16 f08;
    u16 step_a;
    u16 ang_a;
    u16 step_b;
    u16 ang_b;
    s16 f12;
    u16 pad14;
    s16 mode;
    s16 index;
    u16 pad1A;
} Cut_8019070C;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    Work_8019070C work;
    s32 f24;
    s32 cnt;
    u16 ang;
    u16 angStep;
    s32 dec;
    u8 flag;
    u8 f35;
    s16 f36;
    s32 f38;
    Cut_8019070C *modePtr;
} State_8019070C;

typedef struct {
    u8 pad0[8];
    u8 ids[15];
    u8 pad1[0x1B4 - 8 - 15];
    State_8019070C s;
} Global_8019070C;

typedef struct {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
} EntPos_8019070C;

typedef struct Enemy_8019070C {
    u8 pad0[8];
    u8 id;
    u8 pad9[0x10E - 9];
    u16 flag;
    u8 pad110[0x198 - 0x110];
    s32 *base;
} Enemy_8019070C;

extern Global_8019070C gDiedemoCamera;
extern s32 gDiedemoCutTableBase;
extern s32 *gPartsTable;
extern Enemy_8019070C *gPlayerPtr;
extern Enemy_8019070C *g_pEnemy;
extern u16 gPlayerCdirY[];

s32 isFacingDirection(void *arg0, void *arg1);
void initDiedemoVcutArea(void);
s32 prepareDiedemoActorFlags();
s32 setupDiedemoCutState();
s32 updateDiedemoCamera();

/**
 * Sets up the death-demo camera from the killing enemy. Selects the matching camera cut entry by enemy
 * type, chooses an orbit angle/step based on which side the player faces, resolves the target actor
 * position, initializes the camera eye/target state, then applies the cut matrix/flags.
 */
void setupDiedemoCameraFromEnemy(void) {
    EntPos_8019070C *targetPos;
    u8 enemyId;
    Cut_8019070C *cut;
    s8 idIndex;

    gDiedemoCamera.s.f04 = 0;
    gDiedemoCamera.s.angStep = 0;
    idIndex = 14;

    enemyId = gPlayerPtr->id;
    if (enemyId == 52) {
        if ((gPlayerPtr->flag & 1) == 0) {
            enemyId = 51;
        }
    }
    if (enemyId == 57) {
        enemyId = 46;
    }

    while (gDiedemoCamera.ids[idIndex] != enemyId && idIndex > 0) {
        idIndex--;
    }

    cut = (Cut_8019070C *)((s8 *)&gDiedemoCutTableBase + 0x64 + idIndex * 0x1C);
    gDiedemoCamera.s.modePtr = cut;
    gDiedemoCamera.s.cnt = cut->cnt;
    gDiedemoCamera.s.dec = cut->dec;
    gDiedemoCamera.s.ang = (*gPlayerCdirY) & 0xFFF;

    if (isFacingDirection((void *)((u8 *)gPlayerCdirY - 0x76), gPlayerPtr) != 0) {
        gDiedemoCamera.s.ang += cut->ang_a;
        gDiedemoCamera.s.angStep = cut->step_a;
    } else {
        gDiedemoCamera.s.ang += cut->ang_b;
        gDiedemoCamera.s.angStep = cut->step_b;
    }

    switch (cut->mode) {
    case 0:
        if ((gDiedemoCamera.s.flag & 1) == 0) {
            targetPos = (EntPos_8019070C *)((s8 *)gPartsTable + cut->index * 172 + 0x48);
        } else {
            targetPos = (EntPos_8019070C *)((s8 *)g_pEnemy->base + cut->index * 172 + 0x48);
        }
        break;
    case 1:
        targetPos = (EntPos_8019070C *)((s8 *)gPlayerPtr->base + cut->index * 172 + 0x48);
        break;
    default:
        break;
    }

    gDiedemoCamera.s.work.eye.y = targetPos->y + cut->f12;
    gDiedemoCamera.s.f00 = cut->f08;
    gDiedemoCamera.s.f36 = 0;
    gDiedemoCamera.s.work.tgt.x = targetPos->x;
    gDiedemoCamera.s.work.tgt.z = targetPos->z;
    gDiedemoCamera.s.work.tgt.y = targetPos->y - 300;

    initDiedemoVcutArea();
    prepareDiedemoActorFlags();
    setupDiedemoCutState();
    updateDiedemoCamera();
}
