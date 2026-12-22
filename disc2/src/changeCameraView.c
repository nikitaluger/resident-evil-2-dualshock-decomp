/* identical to func_80054884 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void setupCutAndRoomWork(void);
extern u16 gViewIndex[];
extern s8 gPrevViewIndex;
extern s8 gBgChangeFlag;

/**
 * Switches the active camera view to the given index, saves the previous view, marks the background
 * for refresh, and rebuilds cut/room work.
 */
void changeCameraView(u16 viewIndex) {
    u16 prevView;

    prevView = gViewIndex[0];
    gViewIndex[0] = viewIndex;
    gBgChangeFlag = 1;
    gPrevViewIndex = (s8) prevView;
    setupCutAndRoomWork();
}
