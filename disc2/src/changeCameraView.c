/* identical to func_80054884 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void setupCutAndRoomWork(void);
extern u16 gViewIndex[];
extern s8 D_800D8C81;
extern s8 gBgChangeFlag;

void changeCameraView(u16 arg0) {
    u16 temp_v1;

    temp_v1 = gViewIndex[0];
    gViewIndex[0] = arg0;
    gBgChangeFlag = 1;
    D_800D8C81 = (s8) temp_v1;
    setupCutAndRoomWork();
}
