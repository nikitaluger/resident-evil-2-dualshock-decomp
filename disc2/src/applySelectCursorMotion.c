/* adapted from similar verified C in func_801C1E94 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern u8 D_801C394C[];
extern u8 gSelectCameraData[];
extern u8 *gMotionWork;
extern s8 g_selectCursor;
extern u8 g_motionFlags;

/**
 * Applies the selected cursor's motion/camera data to the four motion work slots and starts motion playback.
 */
void applySelectCursorMotion(void) {
    u32 i;
    s8 *cursorPtr;
    u8 *motionTable;
    u8 *motionWork;
    u8 *cameraTable;

    i = 0;
    cursorPtr = &g_selectCursor;
    motionTable = D_801C394C + 0xDC;
    motionWork = gMotionWork;
    cameraTable = gSelectCameraData - 0xE8;
    motionWork += 0x146;
    for (; i < 4; i++) {
        u8 *slot = motionWork + i * 0x248;
        u16 cameraValue;
        u32 motionEntry;
        u32 cameraEntry;
        motionEntry = *cursorPtr * 16;
        motionEntry += (u32)motionTable;
        *(u32 *)(slot + 0xAE) = *(u32 *)(motionEntry + i * 4);
        cameraEntry = *cursorPtr * 8;
        cameraEntry += (u32)cameraTable;
        cameraValue = *(u16 *)(cameraEntry + i * 2);
        *(u16 *)slot = 0;
        *(u16 *)(slot + 0x18) = cameraValue;
    }
    {
        u8 *flags = &g_motionFlags;
        u8 flagsValue = *flags;
        ((u8 *)gSelectCameraData)[0x42] = 0;
        *flags = flagsValue | 1;
    }
}
