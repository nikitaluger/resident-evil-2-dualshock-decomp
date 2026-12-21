/* identical to func_80066138 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u16 v[3];
} Rec6;

extern Rec6 gClimbStepVals;

void advanceAnimationFrame(void *climbWork, s32 arg1, s32 arg2, s32 arg3);

/**
 * Climb init: when the climb state is 0, sets the climb target Y from the
 * step table (plus 0x70000) and advances the state to 1, then advances the
 * animation frame toward the target X/Z at speed 0x200.
 */
void updateClimbInit(u8 *climbWork) {
    Rec6 stepVals;

    stepVals = gClimbStepVals;
    switch (climbWork[6]) {
    case 0:
        *(s32 *)(climbWork + 0x14C) = stepVals.v[0] + 0x70000;
        climbWork[6] = 1;
    case 1:
        advanceAnimationFrame(climbWork, *(s32 *)(climbWork + 0x180), *(s32 *)(climbWork + 0x184), 0x200);
        break;
    }
}
