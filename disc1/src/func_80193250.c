extern s32 gSystemFlg[];
extern s8 gBgLoadActive;
extern s8 gTitleWork;
void func_80031E80(s32, s32);
void TaskSleep(s32);
void func_80191B10(void);

void func_80193250(void) {
    gSystemFlg[0] |= 0x08000000;
    func_80031E80(1, 4);
    TaskSleep(1);
    gBgLoadActive = 1;
    gSystemFlg[0] &= 0xF7FFFFFF;
    func_80191B10();
    gTitleWork = 1;
}
