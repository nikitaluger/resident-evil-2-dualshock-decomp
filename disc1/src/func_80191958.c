void func_80191AA8(void);
void func_80191B10(void);
void TaskSleep(s32);
void initMovieWork(s32);
void func_80059514(void);
void loadCoreSoundVab(s32, s32);

extern s32 gSystemFlg;
extern s8 D_800DFD57;
extern u8 D_800DFD59;
extern u8 D_800DFD5B;
extern s8 gTitleWork;

void func_80191958(void) {
    u8 *p;
    s32 g;
    s8 *q;

    func_80059514();
    loadCoreSoundVab(0x11, 0);
    p = &D_800DFD59;
    *p = 2;
    TaskSleep(1);
    if (gSystemFlg & 2) {
        func_80191AA8();
        if (*p != 0) {
            do {
                TaskSleep(1);
            } while (D_800DFD59 != 0);
        }
        initMovieWork(0);
        while (gSystemFlg & 0x200) {
            TaskSleep(1);
        }
        func_80191B10();
        if (D_800DFD5B == 2) {
            s32 *pg = &gSystemFlg;
            *pg &= ~2;
        }
    } else {
        func_80191AA8();
        func_80191B10();
    }
    D_800DFD57 = 1;
    g = gSystemFlg;
    q = &gTitleWork;
    *q = 1;
    if (g & 8) {
        *q = 3;
    }
    if (g & 0x01000000) {
        *q = 5;
    }
}
