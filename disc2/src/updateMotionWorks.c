/* identical to updateMotionWorks in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
u32 advanceAnimationFrame(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
extern void *gMotionWork;
extern void *gCurrentActor;

/**
 * Advances the animation state machines of the four motion works: for each work it runs the per-state
 * update that steps the current animation frame via advanceAnimationFrame and maintains the frame
 * counters. Called once per frame from the select-screen update loop.
 */
void updateMotionWorks(void) {
    u8 *work;
    u8 *motion;
    u32 i;
    s32 state;
    s32 step;

    work = (u8 *)gMotionWork;
    motion = work + 6;
    for (i = 0; i < 4; i++) {
        gCurrentActor = (void *)work;
        state = *(u8 *)(motion + 2);
        switch (state) {
        case 0:
            switch (motion[0]) {
            case 0:
                *(vs32 *)(motion + 0x146) = 0;
                *(vu16 *)(motion + 0x152) = 0;
                motion[0] = 1;
            case 1:
                if (advanceAnimationFrame(work, *(vu32 *)(motion + 0x102), *(vu32 *)(motion + 0x176), 0x200) != 0) {
                    *(vs32 *)(motion + 0x146) = 1;
                    motion[0] = 2;
                }
                break;
            case 2:
                advanceAnimationFrame(work, *(vu32 *)(motion + 0x102), *(vu32 *)(motion + 0x176), 0x200);
                break;
            case 3:
                if (advanceAnimationFrame(work, *(vu32 *)(motion + 0x102), *(vu32 *)(motion + 0x176), 0x200) != 0) {
                    motion[0] = 4;
                }
                break;
            case 4:
                break;
            }
            break;
        case 1:
            switch (motion[0]) {
            case 0:
                *(vs32 *)(motion + 0x146) = 0;
                *(vu16 *)(motion + 0x152) = 0;
                motion[0] = 1;
            case 1:
                if (advanceAnimationFrame(work, *(vu32 *)(motion + 0x102), *(vu32 *)(motion + 0x176), 0x200) != 0) {
                    *(vs32 *)(motion + 0x146) = 1;
                    motion[0] = 2;
                }
                break;
            case 2:
                advanceAnimationFrame(work, *(vu32 *)(motion + 0x102), *(vu32 *)(motion + 0x176), 0x200);
                break;
            case 3:
                if (advanceAnimationFrame(work, *(vu32 *)(motion + 0x102), *(vu32 *)(motion + 0x176), 0x200) != 0) {
                    motion[0] = 4;
                }
                break;
            case 4:
                break;
            }
            break;
        case 14:
            step = motion[0];
            if (step != 1) {
                if (step < 2) {
                if (step == 0) {
                    advanceAnimationFrame(work, *(vu32 *)(motion + 0x102), *(vu32 *)(motion + 0x176), 0x200);
                }
            }
            } else {
                if (advanceAnimationFrame(work, *(vu32 *)(motion + 0x102), *(vu32 *)(motion + 0x176), 0x200) != 0) {
                    motion[0] = 2;
                }
            }
            break;
        case 11:
            switch (motion[0]) {
            case 0:
                *(vs32 *)(motion + 0x146) = 0;
                *(vu16 *)(motion + 0x152) = 0;
                motion[0] = 1;
            case 1:
                if (advanceAnimationFrame(work, *(vu32 *)(motion + 0x102), *(vu32 *)(motion + 0x176), 0x200) != 0) {
                    *(vs32 *)(motion + 0x146) = 1;
                    motion[0] = 2;
                }
                break;
            case 2:
                advanceAnimationFrame(work, *(vu32 *)(motion + 0x102), *(vu32 *)(motion + 0x176), 0x200);
                break;
            case 3:
                if (advanceAnimationFrame(work, *(vu32 *)(motion + 0x102), *(vu32 *)(motion + 0x176), 0x200) != 0) {
                    motion[0] = 4;
                }
                break;
            case 4:
                break;
            }
            break;
        }
        motion += 0x248;
        work += 0x248;
    }
}
