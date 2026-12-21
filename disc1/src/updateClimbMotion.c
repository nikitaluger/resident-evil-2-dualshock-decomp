typedef struct {
    u16 v[3];
} Rec6;

extern Rec6 D_80011A50;

void updateMotionSequence(void *arg0, s32 arg1, s32 arg2, s32 arg3);

/**
 * Climb helper: state 0 selects motion 2 with hold flag 7 and moves the
 * routine to state 1; state 1 plays the sub-joint animation sequence at
 * forward rate 0x200.
 */
void updateClimbMotion(u8 *pWork) {
    Rec6 motion;

    motion = D_80011A50;
    switch (pWork[6]) {
    case 0:
        *(s32 *)(pWork + 0x14C) = motion.v[0] + 0x70000;
        pWork[6] = 1;
    case 1:
        updateMotionSequence(pWork, *(s32 *)(pWork + 0x180), *(s32 *)(pWork + 0x184), 0x200);
        break;
    }
}
