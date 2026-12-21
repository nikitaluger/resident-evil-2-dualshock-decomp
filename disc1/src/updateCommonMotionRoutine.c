typedef struct {
    u16 v[3];
} MotionIdSet;

extern MotionIdSet gMotionIdSet;

/* ENEMY_WORK fields used by the common motion routine (offsets shared with the
   other matched enemy/player functions). */
typedef struct {
    u8 pad00[6];
    u8 routine2;          /* 0x006: Routine_2, the motion sub-state */
    u8 pad07[0x105];
    s16 water;            /* 0x10C: water height at the actor */
    u8 pad10E[0x36];
    s32 spd_x;            /* 0x144: X speed */
    u8 pad148[4];
    union {
        s32 move;         /* 0x14C: motion number (low byte) + motion count */
        u8 moveNo;
    } u14C;
    u8 pad150[1];
    s8 level;             /* 0x151: motion variant level (0..2) */
    u8 pad152[0x19];
    s8 turnDone;          /* 0x16B: turn animation finished latch */
    u8 pad16C[0x14];
    s32 pSub0Kan;         /* 0x180: current Kan (motion) data pointer */
    s32 pSub0Seq;         /* 0x184: current motion sequence table pointer */
    u8 pad188[0x38];
    u8 neckFlg;           /* 0x1C0: neck/pose flags */
    u8 pad1C1[1];
    s16 ground;           /* 0x1C2: ground height under the actor */
    u8 pad1C4[0x58];
    u16 flags21C;         /* 0x21C: AI work flags */
    u16 timer21E;         /* 0x21E: AI work timer */
    u8 pad220[0x28];
} EmWork;

extern s32 Player_Pos_x;
extern s32 Player_Pos_z;

s32 getTurnDirection(void *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);
u32 updateMotionSequence(void *arg0, u32 arg1, u32 arg2, u32 arg3);

/**
 * Common Routine_2 motion state machine for ENEMY_WORK actors, reached through the
 * per-enemy update tables when Routine_1 is 0.
 * States 0/1 select and play the idle motion, states 2/3 turn the actor toward the
 * player and step the motion number when the turn animation ends, states 4/6 play a
 * caller-supplied motion sequence, state 5 handles the stunned/timer motion, and
 * state 7 clears the AI flag word.
 */
void updateCommonMotionRoutine(EmWork *pEm, s32 pKan, s32 pSeq) {
    MotionIdSet mot;
    s16 turnDir;

    mot = gMotionIdSet;
    switch (pEm->routine2) {
    case 0:
        pEm->u14C.move = mot.v[pEm->level] + 0x70000;
        pEm->routine2 = 1;
        pEm->neckFlg &= 0xED;
        if ((pEm->flags21C & 0x2000) != 0) {
            pEm->u14C.move = 0x70006;
            pEm->routine2 = 4;
            pEm->spd_x = 0;
            pEm->neckFlg |= 0x12;
            if (pEm->water != 0 && pEm->water < pEm->ground - 500) {
                pEm->u14C.move = mot.v[pEm->level] + 0x70000;
                pEm->routine2 = 1;
            }
            break;
        }
    case 1:
        updateMotionSequence(pEm, pEm->pSub0Kan, pEm->pSub0Seq, 0x200);
        break;
    case 2:
        turnDir = getTurnDirection(pEm, Player_Pos_x, Player_Pos_z, 1);
        pEm->u14C.move = 0x70009;
        if (turnDir < 0) {
            pEm->u14C.move = 0x7000B;
        }
        pEm->routine2 = 3;
        pEm->turnDone = 0;
    case 3:
        if (updateMotionSequence(pEm, pEm->pSub0Kan, pEm->pSub0Seq, 0x200) != 0 &&
            pEm->turnDone == 0) {
            pEm->turnDone = 1;
            pEm->u14C.moveNo++;
        }
        break;
    case 4:
        pEm->routine2 += updateMotionSequence(pEm, pKan, pSeq, 0x200);
        break;
    case 5:
        pEm->neckFlg &= 0xED;
        if (pEm->timer21E >= 0x1771) {
            pEm->neckFlg |= 0x12;
        }
        pEm->u14C.move = 0x70006;
        break;
    case 6:
        pEm->routine2 += updateMotionSequence(pEm, pKan, pSeq, 0x10200);
        break;
    case 7:
        pEm->routine2 = 0;
        pEm->flags21C &= 0xDFFF;
        break;
    }
}
