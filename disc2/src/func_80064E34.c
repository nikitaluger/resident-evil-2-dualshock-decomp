/* identical to func_80064E5C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_800638D0 (matched), with its names changed by decompdecomp */
void stepTurnTowardAngle(void *, s16, s32);
s32 getTurnStepTowardAngle(void *, s16, s32);
extern s16 gPlayerCdirY[];

void func_80064E34(void *arg0) {
    if (getTurnStepTowardAngle(arg0, gPlayerCdirY[0], 0x50) == 0) {
        *(s32 *)((u8 *)arg0 + 4) = 1;
        return;
    }
    stepTurnTowardAngle(arg0, gPlayerCdirY[0], 0xA0);
}
