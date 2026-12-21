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

extern Global_8019070C dieDemo;
extern s32 updateTitleLogo;
extern s32 *pPartsWork;
extern Enemy_8019070C *pPlayerEnemy;
extern Enemy_8019070C *gEnemy1Ptr;
extern u16 gPlayerFacingY[];

s32 isEnemyInFrontSector(void *arg0, void *arg1);
void initDieDemoCameraMatrix(void);
s32 updateDieDemoEntityFlags();
s32 setupDieDemoCameraView();
s32 updateDieDemoCamera();

/**
 * Selects and initializes the death-demo camera cut for a blood death. Finds the cut entry for the
 * current enemy, computes the initial camera angle and target position, then starts the camera
 * matrix/view update.
 */
void initDieDemoBloodCamera(void) {
    EntPos_8019070C *targetPos;
    u8 enemyId;
    Cut_8019070C *cut;
    s8 idIndex;

    dieDemo.s.f04 = 0;
    dieDemo.s.angStep = 0;
    idIndex = 14;

    enemyId = pPlayerEnemy->id;
    if (enemyId == 52) {
        if ((pPlayerEnemy->flag & 1) == 0) {
            enemyId = 51;
        }
    }
    if (enemyId == 57) {
        enemyId = 46;
    }

    while (dieDemo.ids[idIndex] != enemyId && idIndex > 0) {
        idIndex--;
    }

    cut = (Cut_8019070C *)((s8 *)&updateTitleLogo + 0x64 + idIndex * 0x1C);
    dieDemo.s.modePtr = cut;
    dieDemo.s.cnt = cut->cnt;
    dieDemo.s.dec = cut->dec;
    dieDemo.s.ang = (*gPlayerFacingY) & 0xFFF;

    if (isEnemyInFrontSector((void *)((u8 *)gPlayerFacingY - 0x76), pPlayerEnemy) != 0) {
        dieDemo.s.ang += cut->ang_a;
        dieDemo.s.angStep = cut->step_a;
    } else {
        dieDemo.s.ang += cut->ang_b;
        dieDemo.s.angStep = cut->step_b;
    }

    switch (cut->mode) {
    case 0:
        if ((dieDemo.s.flag & 1) == 0) {
            targetPos = (EntPos_8019070C *)((s8 *)pPartsWork + cut->index * 172 + 0x48);
        } else {
            targetPos = (EntPos_8019070C *)((s8 *)gEnemy1Ptr->base + cut->index * 172 + 0x48);
        }
        break;
    case 1:
        targetPos = (EntPos_8019070C *)((s8 *)pPlayerEnemy->base + cut->index * 172 + 0x48);
        break;
    default:
        break;
    }

    dieDemo.s.work.eye.y = targetPos->y + cut->f12;
    dieDemo.s.f00 = cut->f08;
    dieDemo.s.f36 = 0;
    dieDemo.s.work.tgt.x = targetPos->x;
    dieDemo.s.work.tgt.z = targetPos->z;
    dieDemo.s.work.tgt.y = targetPos->y - 300;

    initDieDemoCameraMatrix();
    updateDieDemoEntityFlags();
    setupDieDemoCameraView();
    updateDieDemoCamera();
}
