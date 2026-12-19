/* Door transition work area (DOOR_EX), shared with doorExRcut and
 * updateCameraOrbitView. Only the fields this task loop touches are laid out. */
typedef struct DOOR_EX {
    u8 pad0[0x3C];
    u8 cnt;     /* 0x3C: frames left in this transition phase */
    u8 cnt_max; /* 0x3D: initial frame count */
    u8 rno;     /* 0x3E: door routine number */
    u8 flg;     /* 0x3F: bit 6 = transition plays without a room cut */
} DOOR_EX;

/* The player's enemy work, walked here as the door-transition actor. */
typedef struct ENEMY_WORK {
    s32 Be_flg; /* 0x000: behaviour flags */
    u8 pad04[0x38 - 4];
    s32 Pos_x; /* 0x038: world position, passed as a vector */
    u8 pad3C[0x14C - 0x3C];
    s32 Move_word; /* 0x14C: Move_no, Move_cnt, Hokan_flg and Mplay_flg packed as bytes */
    u8 pad150[0x180 - 0x150];
    s32 pSub0_kan_t_ptr; /* 0x180: Kan table of the current motion */
    s32 pSub0_seq_t_ptr; /* 0x184: Seq table of the current motion */
    u8 pad188[0x198 - 0x188];
    s32 pSin_parts_ptr; /* 0x198: body-part work array */
    u8 pad19C[0x204 - 0x19C];
    void (*pTbefore_func)(void *); /* 0x204: callback before the parts are drawn */
    void (*pTafter_func)(void *);  /* 0x208: callback after the parts are drawn */
} ENEMY_WORK;

extern void *D_800CE330;
extern ENEMY_WORK *D_800CFE14;
extern u8 D_800DCC1C;
extern DOOR_EX Dworkext;

s32 updateMotionSequence(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void setupEntityPartsMatrices(void *arg0, s32 arg1, s32 arg2, void *arg3);
void func_8002C1A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8002C2B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void TaskSleep(s32 arg0);
void updateCameraOrbitView(void);

/**
 * Door-transition task: each frame it advances the player's motion sequence,
 * configures the two door-exit mark sprites, updates the orbiting camera, runs
 * the player's before/after callbacks, rebuilds the parts matrices and sleeps
 * one frame. It repeats while the door work frame count is non-zero (the same
 * count drives the camera orbit), then reloads it with 0x3C frames.
 */
void updateDoorTransition(void) {
    ENEMY_WORK *pPlayer;
    DOOR_EX *pDoorEx;
    u8 *pCnt;
    void (*callback)(void *);

    pPlayer = D_800CFE14;
    D_800CE330 = pPlayer;
    pDoorEx = &Dworkext;
    if (D_800DCC1C != 0) {
        pCnt = &pDoorEx->cnt;
        do {
            if (pDoorEx->flg & 0x40) {
                updateMotionSequence(pPlayer, pPlayer->pSub0_kan_t_ptr, pPlayer->pSub0_seq_t_ptr, 0x200);
            } else {
                if (pDoorEx->cnt == 0xA) {
                    pPlayer->Move_word = 0x70001;
                    updateMotionSequence(pPlayer, pPlayer->pSub0_kan_t_ptr, pPlayer->pSub0_seq_t_ptr, 0x200);
                }
                if (pDoorEx->cnt < 0xA) {
                    updateMotionSequence(pPlayer, pPlayer->pSub0_kan_t_ptr, pPlayer->pSub0_seq_t_ptr, 0x200);
                } else {
                    updateMotionSequence(pPlayer, pPlayer->pSub0_kan_t_ptr, pPlayer->pSub0_seq_t_ptr, 0x100);
                }
            }
            func_8002C1A0(0x200, 0, 6, 1);
            func_8002C2B0(0, 0x400, 0xFFFFFF, 0);
            func_8002C1A0(0x203, 0, 7, 3);
            func_8002C2B0(3, 0x400, 0xFFFFFF, 0);
            updateCameraOrbitView();
            callback = pPlayer->pTbefore_func;
            if (callback != NULL) {
                callback(pPlayer);
            }
            setupEntityPartsMatrices(pPlayer, pPlayer->pSin_parts_ptr, pPlayer->Be_flg, &pPlayer->Pos_x);
            callback = pPlayer->pTafter_func;
            if (callback != NULL) {
                callback(pPlayer);
            }
            TaskSleep(1);
            (*pCnt)--;
        } while (pDoorEx->cnt != 0);
    }
    pDoorEx->cnt = 0x3C;
}
