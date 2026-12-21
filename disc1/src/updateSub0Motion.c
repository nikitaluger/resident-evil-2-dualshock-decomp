typedef struct {
    u16 v[3];
} MotionIdSet;

extern MotionIdSet gMotionIdSet;

void updateMotionSequence(void *arg0, s32 arg1, s32 arg2, s32 arg3);

/* Partial ENEMY_WORK view for the sub-motion-0 runner (names shared with
   updateCommonMotionRoutine's EmWork view). */
typedef struct {
    u8 pad00[6];
    u8 routine2;      /* 0x006: motion sub-state */
    u8 pad07[0x14C - 7];
    union {
        s32 move;     /* 0x14C: motion number (low byte) + motion count */
        u8 moveNo;
    } u14C;
    u8 pad150[1];
    s8 level;         /* 0x151: motion variant level (0..2) */
    u8 pad152[0x180 - 0x152];
    s32 pSub0Kan;     /* 0x180: current Kan (motion) data pointer */
    s32 pSub0Seq;     /* 0x184: current motion sequence table pointer */
} EmWork;

/**
 * Sub-motion-0 state machine: on state 0 it latches the motion id for the actor's
 * motion level (biased by 0x70000) into the motion-number field and moves to state 1;
 * state 0 falls through, so the sequence is started in the same frame. State 1 runs
 * updateMotionSequence with the sub-0 Kan/sequence pointers and flag 0x200.
 */
void updateSub0Motion(EmWork *pEm) {
    MotionIdSet mot;

    mot = gMotionIdSet;
    switch (pEm->routine2) {
    case 0:
        pEm->u14C.move = mot.v[pEm->level] + 0x70000;
        pEm->routine2 = 1;
    case 1:
        updateMotionSequence(pEm, pEm->pSub0Kan, pEm->pSub0Seq, 0x200);
        break;
    }
}
