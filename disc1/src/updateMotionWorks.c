u32 updateMotionSequence(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
extern void *D_800CFE14;
extern void *D_800CE330;

/**
 * Per-frame update of the four motion works: for each work it dispatches on the work mode (0, 1, 11,
 * 14) and the sequence state (0-4), starts or advances the current keyframe through
 * updateMotionSequence, and latches the finished state. The work being processed is published as
 * D_800CE330 for the kan-frame code.
 */
void updateMotionWorks(void) {
    u8 *pWork;
    u8 *pState;
    u32 slot;
    s32 mode;
    s32 seqState;

    pWork = (u8 *)D_800CFE14;
    pState = pWork + 6;
    for (slot = 0; slot < 4; slot++) {
        D_800CE330 = (void *)pWork;
        mode = *(u8 *)(pState + 2);
        switch (mode) {
        case 0:
            switch (pState[0]) {
            case 0:
                *(vs32 *)(pState + 0x146) = 0;
                *(vu16 *)(pState + 0x152) = 0;
                pState[0] = 1;
            case 1:
                if (updateMotionSequence(pWork, *(vu32 *)(pState + 0x102), *(vu32 *)(pState + 0x176), 0x200) != 0) {
                    *(vs32 *)(pState + 0x146) = 1;
                    pState[0] = 2;
                }
                break;
            case 2:
                updateMotionSequence(pWork, *(vu32 *)(pState + 0x102), *(vu32 *)(pState + 0x176), 0x200);
                break;
            case 3:
                if (updateMotionSequence(pWork, *(vu32 *)(pState + 0x102), *(vu32 *)(pState + 0x176), 0x200) != 0) {
                    pState[0] = 4;
                }
                break;
            case 4:
                break;
            }
            break;
        case 1:
            switch (pState[0]) {
            case 0:
                *(vs32 *)(pState + 0x146) = 0;
                *(vu16 *)(pState + 0x152) = 0;
                pState[0] = 1;
            case 1:
                if (updateMotionSequence(pWork, *(vu32 *)(pState + 0x102), *(vu32 *)(pState + 0x176), 0x200) != 0) {
                    *(vs32 *)(pState + 0x146) = 1;
                    pState[0] = 2;
                }
                break;
            case 2:
                updateMotionSequence(pWork, *(vu32 *)(pState + 0x102), *(vu32 *)(pState + 0x176), 0x200);
                break;
            case 3:
                if (updateMotionSequence(pWork, *(vu32 *)(pState + 0x102), *(vu32 *)(pState + 0x176), 0x200) != 0) {
                    pState[0] = 4;
                }
                break;
            case 4:
                break;
            }
            break;
        case 14:
            seqState = pState[0];
            if (seqState != 1) {
                if (seqState < 2) {
                if (seqState == 0) {
                    updateMotionSequence(pWork, *(vu32 *)(pState + 0x102), *(vu32 *)(pState + 0x176), 0x200);
                }
            }
            } else {
                if (updateMotionSequence(pWork, *(vu32 *)(pState + 0x102), *(vu32 *)(pState + 0x176), 0x200) != 0) {
                    pState[0] = 2;
                }
            }
            break;
        case 11:
            switch (pState[0]) {
            case 0:
                *(vs32 *)(pState + 0x146) = 0;
                *(vu16 *)(pState + 0x152) = 0;
                pState[0] = 1;
            case 1:
                if (updateMotionSequence(pWork, *(vu32 *)(pState + 0x102), *(vu32 *)(pState + 0x176), 0x200) != 0) {
                    *(vs32 *)(pState + 0x146) = 1;
                    pState[0] = 2;
                }
                break;
            case 2:
                updateMotionSequence(pWork, *(vu32 *)(pState + 0x102), *(vu32 *)(pState + 0x176), 0x200);
                break;
            case 3:
                if (updateMotionSequence(pWork, *(vu32 *)(pState + 0x102), *(vu32 *)(pState + 0x176), 0x200) != 0) {
                    pState[0] = 4;
                }
                break;
            case 4:
                break;
            }
            break;
        }
        pState += 0x248;
        pWork += 0x248;
    }
}
