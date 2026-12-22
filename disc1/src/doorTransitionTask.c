typedef struct {
    u32 Be_flg;
    u8 pad4[0x34];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    u8 pad3E[0x198 - 0x3E];
    void *pSin_parts_ptr;
    u8 pad19C[0x204 - 0x19C];
    void (*pTbefore_func)(void *);
    void (*pTafter_func)(void *);
} ENEMY_WORK;

typedef struct {
    u8 pad0[0x3C];
    u8 cnt;
    u8 pad3D;
    u8 rno;
    u8 flg;
} DOOR_EX_WORK;

typedef struct {
    s16 X;
    s16 Y;
    u16 Idx;
    u16 Cnt;
} DOOR_LINE;

extern ENEMY_WORK *pEnemy;
extern void *gPlayerEm;
extern s32 gExBattleRandomMask;
extern DOOR_EX_WORK Dworkext;
extern DOOR_LINE Door_line0[];
extern u8 gSystemFlg[];

void setFadeMode(s32, s32, s32, s32);
s32 setupEntityPartsMatrices(ENEMY_WORK *, s32, u32, void *);
void TaskSleep(s32);
void initSoundVoice(void);
void clearFlagBit(s32, u32);
void bgSetMode(s32, s32);
void clearFadeSlot(s32);

/**
 * Per-frame task for a door transition: for each remaining transition step it runs the entity's
 * before/after callbacks, updates the player's part matrices and sleeps one frame. When the steps run
 * out it either completes the transition (restoring the system flag, camera and background mode) or
 * arms the door-line table for the next stage, then lets the door subsystem advance.
 */
void doorTransitionTask(void) {
    ENEMY_WORK *pEm;
    DOOR_EX_WORK *pEx;
    u8 *pSys;

    pEx = &Dworkext;
    pEm = pEnemy;
    gPlayerEm = pEm;
    while (pEx->cnt != 0) {
        if (pEx->cnt == 0xF) {
            setFadeMode(0x200, 0x800, 7, 3);
        }
        if (pEm->pTbefore_func != NULL) {
            pEm->pTbefore_func(pEm);
        }
        setupEntityPartsMatrices(pEm, (s32) pEm->pSin_parts_ptr, pEm->Be_flg, &pEm->Pos_x);
        if (pEm->pTafter_func != NULL) {
            pEm->pTafter_func(pEm);
        }
        TaskSleep(1);
        pEx->cnt--;
    }
    if ((pEx->flg & 0x40) != 0) {
        initSoundVoice();
        pSys = (u8 *) &gSystemFlg;
        *(s32 *) pSys &= ~0x02000000;
        clearFlagBit((s32) (pSys + 0x4EB8), 0x3F);
        pEx->rno = 4;
        gExBattleRandomMask ^= 0xFF;
        bgSetMode(2, 0);
    } else {
        Door_line0[0].X = 0x36;
        Door_line0[0].Y = 0x5F;
        Door_line0[0].Cnt = 0x15;
        Door_line0[1].X = 0x26;
        Door_line0[1].Y = 0x7B;
        Door_line0[0].Idx = 0;
        Door_line0[1].Idx = 0;
        Door_line0[1].Cnt = 0x1F;
        bgSetMode(1, 0);
    }
    clearFadeSlot(3);
}
