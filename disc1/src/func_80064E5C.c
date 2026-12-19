/* identical to func_800638D0 (matched), with its names changed by decompdecomp */
void turnAngleToward(void *, s16, s32);
s32 angleRemaining(void *, s16, s32);
extern s16 Player_Cdir_y[];

void func_80064E5C(void *arg0) {
    if (angleRemaining(arg0, Player_Cdir_y[0], 0x50) == 0) {
        *(s32 *)((u8 *)arg0 + 4) = 1;
        return;
    }
    turnAngleToward(arg0, Player_Cdir_y[0], 0xA0);
}
