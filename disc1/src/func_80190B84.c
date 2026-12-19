void func_80076A28(s32 *, s32);
void func_80191B10(void);
void loadCoreSoundVab(s32, s32);
s32 titleMojiDisp(u8, s32, s32, s32);
s32 titleFadeWait(s32);
extern s32 gSystemFlg;
extern s32 gStatusFlags[];
extern s32 D_800D46B8;
extern u8 gTitleWork[];
extern u8 gTitleSubRoutine0;
extern u8 gTitleSubPhase;
extern u8 gTitleCursor;
extern u8 D_80197042;

void func_80190B84(void) {
    u8 *p;
    s32 temp_a0;
    s32 var_a0;
    s32 *pf;

    p = gTitleWork;
    temp_a0 = gTitleSubPhase & 0xFF;
    switch (temp_a0) {
    case 0:
        D_80197042 = 0;
        gTitleSubPhase += 1;
    case 1:
        if (p[7] < 2U) {
            if (titleFadeWait(0) != 0) {
                p[3] = p[3] + 1;
            }
        } else {
            if (titleFadeWait(1) != 0) {
                p[3] = p[3] + 1;
            }
        }
        break;
    case 2:
        switch (gTitleCursor) {
        case 1:
            p[0] = 2;
            gTitleSubRoutine0 = 3;
            gStatusFlags[-25] |= 0x20000;
            break;
        case 0:
            p[0] = 2;
            gTitleSubRoutine0 = 2;
            break;
        case 2:
            p[0] = 7;
            break;
        case 3:
            D_800D46B8 = 0;
            gStatusFlags[0] = 0;
            func_80076A28(&gStatusFlags[0], 0x1419);
            gSystemFlg &= 0xFEFFFFFF;
            loadCoreSoundVab(0x11, 0);
            func_80191B10();
            p[0] = 1;
            break;
        }
        break;
    }
    titleMojiDisp(p[7], 3, 0, 0);
}
