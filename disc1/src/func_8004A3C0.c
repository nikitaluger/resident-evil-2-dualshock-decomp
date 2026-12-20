s32 func_80031E80(s32, s32);
void TaskSleep(s32);
extern s32 D_800CE328;
extern s16 Save_stage_no;

void func_8004A3C0(void) {
    s32 v;
    s32 sep_v;
    s32 k;

    v = func_80031E80(2, Save_stage_no + 8);
    k = 0x8011A000;
    v = (v + 3) & ~3;
    sep_v = k + v; v = sep_v;
    D_800CE328 = v;
    TaskSleep(1);
}
