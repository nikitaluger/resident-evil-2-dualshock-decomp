/**
 * Actor motion state machine: initializes motion state (0), advances animation and moves (1),
 * or finalizes (2). Used by the common enemy/actor update routine.
 */
void moveActorByVelocity(void *actor, s32 arg);
s32 advanceAnimationFrame(void *actor, s32 arg1, s32 arg2, s32 arg3);
void enemySeRequest(s32 id, void *actor);

typedef struct {
    u8 pad0[5];
    u8 motionState;   /* 0x05 */
    u8 pad6[0x148 - 6];
    s16 unk148;       /* 0x148 */
    s32 unk14C;       /* 0x14C */
    s32 unk144;       /* 0x144 */
    u8 pad148[0x14E - 0x148 - 4];
    u8 moveFlag;      /* 0x14E */
    u8 pad14F[0x1C0 - 0x14F];
    u8 flags1C0;      /* 0x1C0 */
    u8 pad1C1[0x1D3 - 0x1C1];
    u8 flags1D3;      /* 0x1D3 */
} ActorWork;

void updateActorMotionStep(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1 = *(u8 *)((u8 *)arg0 + 6);

    switch (temp_v1) {
    case 0:
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x148) = 0;
        *(s32 *)((u8 *)arg0 + 0x14C) = (*(u8 *)((u8 *)arg0 + 5) & 1) + 0x30003;
        *(s32 *)((u8 *)arg0 + 0x144) = (*(u8 *)((u8 *)arg0 + 5) & 1) * 0x190 - 0xC8;
        *(u8 *)((u8 *)arg0 + 0x1D3) |= 0x80;
        *(u8 *)((u8 *)arg0 + 0x1C0) |= 0x12;
        enemySeRequest(*(u8 *)((u8 *)arg0 + 6) - 1, arg0);
        *(s32 *)arg0 &= ~4;
        /* fall through */
    case 1:
        if (*(u8 *)((u8 *)arg0 + 0x14E) != 0) {
            moveActorByVelocity(arg0, 0);
        }
        *(u8 *)((u8 *)arg0 + 6) += advanceAnimationFrame(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        *(s32 *)((u8 *)arg0 + 4) = 1;
        *(u8 *)((u8 *)arg0 + 0x1D3) = 0;
        *(u8 *)((u8 *)arg0 + 0x1C0) &= 0xED;
        break;
    }
}
