/* identical to updateActorMotionSeq in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 advanceAnimationFrame(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 gGameStatusFlag[];

typedef struct {
    u16 v[3];
} SeqTbl;
extern SeqTbl g_motionSeqOfs;

typedef struct {
    u8 pad0[0x6];
    u8 state;
    u8 pad7;
    u8 type;
    u8 pad9[0x105];
    u16 angle;
    u8 pad110[0x3C];
    s32 seqOfs;
    u8 pad150;
    s8 variant;
    u8 pad152[0x6];
    u16 waitTimer;
    u8 pad15A[0x26];
    s32 kan;
    s32 seq;
} MotionSeqWork;

/**
 * Runs an actor's motion sequence: state 0 picks the variant's base sequence
 * offset, clears two status flags and starts the wait; after 0x12D frames, a
 * type-0xB actor facing one of a few directions moves to the next sequence, and
 * state 2 waits for the animation to finish before switching to the final one.
 * Every state advances the actor's animation frames.
 */
void updateActorMotionSeq(MotionSeqWork *arg0) {
    SeqTbl tbl;
    tbl = g_motionSeqOfs;
    switch (arg0->state) {
    case 0:
        arg0->seqOfs = tbl.v[arg0->variant] + 0x70000;
        arg0->state = 1;
        gGameStatusFlag[0] &= ~0x80;
        gGameStatusFlag[0] &= ~0x40;
        arg0->waitTimer = 0;
    case 1:
        advanceAnimationFrame(arg0, arg0->kan, arg0->seq, 0x200);
        if ((s16)(++arg0->waitTimer) >= 0x12D && arg0->type == 0xB) {
            u32 x;
            x = arg0->angle & 0xFFF;
            if (x == 0x13 || x < 2 || x == 8) {
                arg0->seqOfs = 0x70011;
                arg0->state = 2;
            }
        }
        break;
    case 2:
        if (advanceAnimationFrame(arg0, arg0->kan, arg0->seq, 0x200) != 0) {
            arg0->seqOfs = 0x70012;
            arg0->state = 3;
        }
        break;
    case 3:
        advanceAnimationFrame(arg0, arg0->kan, arg0->seq, 0x200);
        break;
    }
}
