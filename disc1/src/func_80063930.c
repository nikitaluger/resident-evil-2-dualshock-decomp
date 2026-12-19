s32 angleRemaining(void *, s32, s32);
void turnAngleToward(void *, s32, s32);
extern s16 Player_Cdir_y[];

void func_80063930(void *arg0) {
    if (angleRemaining(arg0, Player_Cdir_y[0] + 0x800, 0x50) == 0) {
        *(s32 *)((s8 *)arg0 + 4) = 1;
        return;
    }
    turnAngleToward(arg0, Player_Cdir_y[0] + 0x800, 0xA0);
}
