/* identical to func_80191670 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 fadeSet(s32, s32, s32, s32);
s32 fadeAdjust(s32, s32, s32, s32);
u32 fadeGetStatus(s32);
s32 soundEffect(s32, s32);
extern u8 titleWork[];
extern u8 g_titleFadePhase;

/**
 * Title-screen fade state machine: advances g_titleFadePhase through the title's fade sequence, waits
 * for each fade to finish (counting wait frames in titleWork[0x42]), then starts the final fade and
 * returns 1. A non-zero fastFade takes the short path, starting the second fade immediately or
 * skipping the wait.
 */
s32 updateTitleFade(s32 fastFade) {
    s32 var_a1;
    u8 *title = (u8 *)&titleWork;

    if (fastFade == 0) {
        switch (g_titleFadePhase) {
        case 0:
            soundEffect(0x04000000, 0);
            fadeSet(0x100, -0x800, 7, 1);
            g_titleFadePhase++;
            /* fallthrough */
        case 1:
            if (fadeGetStatus(0) != 0) {
                title[0x42]++;
            }
            return 0;
        case 2:
            fadeSet(0x200, 0x80, 7, 1);
            fadeAdjust(0, 0x1000, 0x101010, 0);
            g_titleFadePhase++;
            goto block_17;
        case 3:
            goto block_17;
        default:
            return 0;
        }
    }
    if (g_titleFadePhase != 0) {
        if (g_titleFadePhase != 1) {
            return 0;
        }
        goto block_17;
    }
    fadeSet(0x200, 0x1800, 7, 1);
    fadeAdjust(0, 0x200, 0x101010, 0);
    g_titleFadePhase++;
block_17:
    if (fadeGetStatus(0) == 0) {
        return 0;
    }
    fadeSet(0x200, 0, 7, 1);
    fadeAdjust(0, 0x7FFF, 0xFFFFFF, 0);
    return 1;
}
