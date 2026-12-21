/* identical to func_80063930 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 getTurnStepTowardAngle(void *, s32, s32);
void stepTurnTowardAngle(void *, s32, s32);
extern s16 gPlayerCdirY[];

void func_80063908(void *arg0) {
    if (getTurnStepTowardAngle(arg0, gPlayerCdirY[0] + 0x800, 0x50) == 0) {
        *(s32 *)((s8 *)arg0 + 4) = 1;
        return;
    }
    stepTurnTowardAngle(arg0, gPlayerCdirY[0] + 0x800, 0xA0);
}
