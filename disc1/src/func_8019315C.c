extern u8 gSystemFlg[];
extern s8 gBgLoadActive[];
extern u8 gTitleWork;
extern u8 gTitleSubRoutine0;
void func_80191B10(void);
s32 func_80031E80(s32, s32);
s32 TaskSleep(s32);

void func_8019315C(void) {
    s32 temp_a0;
    s32 *p1;
    s8 *p0;

    p0 = gBgLoadActive;
    p1 = gSystemFlg;
    *p0 = 0;
    *p1 |= 0x400;
    func_80031E80(1, 1);
    TaskSleep(1);
    *p0 = 1;
    if (*p1 & 0x400) {
        temp_a0 = *p1 & ~0x400;
        *p1 = temp_a0;
        if (*p1 & 8) {
            gTitleWork = 3;
            return;
        }
        if (temp_a0 & 0x01000000) {
            gTitleWork = 5;
            return;
        }
        func_80191B10();
        gTitleWork = 1;
        return;
    }
    *p1 &= 0xFFFDFFFF;
    gTitleSubRoutine0 = 3;
}
