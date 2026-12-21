u32 updateMotionSequence(u8 *work, u32 pKan, u32 pMotion, u32 flags);
extern s32 gGameStatusFlags[];

typedef struct {
    u16 v[3];
} S_moveNoTbl;

extern S_moveNoTbl gPlMoveNoTbl;

typedef struct {
    u8 pad0[0x6];
    u8 Routine_2;      /* 0x06: motion sub-routine state */
    u8 pad7;
    u8 Id;             /* 0x08 */
    u8 pad9[0x105];
    u16 Type;          /* 0x10E */
    u8 pad110[0x3C];
    s32 Move_no;       /* 0x14C */
    u8 pad150;
    s8 Move_sel;       /* 0x151: selects a move number from gPlMoveNoTbl */
    u8 pad152[0x6];
    u16 Timer0;        /* 0x158 */
    u8 pad15A[0x26];
    s32 pKan;          /* 0x180 */
    s32 pMotion;       /* 0x184 */
} S_plMotion;

/**
 * Drives a scripted player motion sequence. State 0 starts it: the move number is
 * taken from gPlMoveNoTbl, two status flags are cleared and the frame timer is reset.
 * State 1 plays the motion, and after 0x12D frames on an Id-0xB actor it checks the
 * actor type and switches to the next motion. State 2 waits for that motion to end
 * and switches to a third one, which state 3 then keeps playing.
 */
void plUpdateMotionRoutine(S_plMotion *p) {
    S_moveNoTbl tbl;

    tbl = gPlMoveNoTbl;
    switch (p->Routine_2) {
    case 0:
        p->Move_no = tbl.v[p->Move_sel] + 0x70000;
        p->Routine_2 = 1;
        gGameStatusFlags[0] &= ~0x80;
        gGameStatusFlags[0] &= ~0x40;
        p->Timer0 = 0;
    case 1:
        updateMotionSequence(p, p->pKan, p->pMotion, 0x200);
        if ((s16)(++p->Timer0) >= 0x12D && p->Id == 0xB) {
            u32 x;
            x = p->Type & 0xFFF;
            if (x == 0x13 || x < 2 || x == 8) {
                p->Move_no = 0x70011;
                p->Routine_2 = 2;
            }
        }
        break;
    case 2:
        if (updateMotionSequence(p, p->pKan, p->pMotion, 0x200) != 0) {
            p->Move_no = 0x70012;
            p->Routine_2 = 3;
        }
        break;
    case 3:
        updateMotionSequence(p, p->pKan, p->pMotion, 0x200);
        break;
    }
}
