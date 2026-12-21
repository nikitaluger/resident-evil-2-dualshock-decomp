void soundEffect(s32 arg0, s32 arg1);
void applySelectCursorMotion(void);
void updateMotionTracks(void);

extern u8 g_motionFlags;
extern s32 keyTrigger;
extern s32 padTrigger;
extern u16 gItemGetSequenceActive;
extern s32 g_selectCursor;
extern u8 gSelectCameraData[];

/**
 * Per-frame select screen update.  While no motion is running (g_motionFlags
 * bit 0 clear) it handles input: the confirm buttons switch the screen state to
 * 3 and return, while the direction inputs move the cursor between entries 0..3
 * (wrapping), refresh the selected model and play a sound.  Motion tracks are
 * updated at the end.
 */
void updateSelectScreen(void) {
    u8 *pSelectWork;
    s8 cursor;

    pSelectWork = (u8 *)gSelectCameraData + 0x40;
    if (g_motionFlags & 1) {
        goto tail;
    }
    if ((keyTrigger & 0x1000) || (padTrigger & 0x800)) {
        *pSelectWork = 3;
        soundEffect(0x04060000, 0);
        return;
    }
    if (gItemGetSequenceActive & 0x8000) {
        if (((g_selectCursor & 0x020000FF) == 0x02000001) || ((g_selectCursor & 0x040000FF) == 0x04000000)) {
            goto tail;
        }
        cursor = *(u8 *)&g_selectCursor - 1;
        *(u8 *)&g_selectCursor = cursor;
        if (cursor < 0) {
            *(u8 *)&g_selectCursor = 3;
        }
        applySelectCursorMotion();
        soundEffect(0x04040000, 0);
    }
    if ((gItemGetSequenceActive & 0x2000) && ((*(s32 *)(pSelectWork + 0x784) & 0x040000FF) != 0x04000002)) {
        cursor = *(u8 *)(pSelectWork + 0x784) + 1;
        *(u8 *)(pSelectWork + 0x784) = cursor;
        if (cursor >= 4) {
            *(u8 *)(pSelectWork + 0x784) = 0;
        }
        applySelectCursorMotion();
        soundEffect(0x04040000, 0);
    }
tail:
    updateMotionTracks();
}
