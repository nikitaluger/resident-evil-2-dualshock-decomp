typedef struct { s16 x, y, w, h; } Rect8;
void LoadImage(Rect8 *rect, s32 src);
void DrawSync(s32 arg0);
s32 bgSetMode(s32 arg0, s32 arg1);
extern Rect8 D_80010AE0;
extern Rect8 D_80010AE8;
extern s32 gRodemBufPtr[];
extern s32 gSystemFlg[];
extern u16 gVmDispAttribute;
extern u16 gVmDispIsRgb24;
extern u8 gVmWork[];
extern u8 gVmWorkStep;
extern s8 gBgChangeFlag;

/**
 * Restores the clear background after movie playback: while the movie attributes
 * allow it, reloads the clear image from the rodem buffer into VRAM, puts the
 * background back into room mode, and clears the movie bits of the system flags.
 * gVmWorkStep (Vm_work+0x17) sequences the teardown over successive calls.
 */
void restoreMovieBackground(void) {
    Rect8 clearRectA;
    Rect8 clearRectB;
    u8 *vmWork;

    clearRectA = D_80010AE0;
    clearRectB = D_80010AE8;
    vmWork = gVmWork;
    if (gVmDispAttribute & 8) {
        if (gVmDispIsRgb24 != 0) {
            switch (gVmWorkStep) {
            case 0:
                if (gVmDispAttribute & 4) {
s32 __repair_branch_temp_0;

                    s32 *pRodemBuf = &gRodemBufPtr[0];
                    __repair_branch_temp_0 = (*pRodemBuf - 0x3C10 + 0xF) & ~0xF;
                    *pRodemBuf -= 0x3C10;
                    LoadImage(&clearRectB, __repair_branch_temp_0);
                    __repair_branch_temp_0 = *pRodemBuf + 0xFFFED3F0;
                    *(s32 *)&clearRectA.w = 0xF000A0;
                    *pRodemBuf = __repair_branch_temp_0;
                    LoadImage(&clearRectA, (__repair_branch_temp_0 + 0xF) & ~0xF);
                    DrawSync(0);
                    bgSetMode(0, 0);
                    gBgChangeFlag = 1;
                } else {
s32 __repair_branch_temp_1;

                    __repair_branch_temp_1 = gRodemBufPtr[0] + 0xFFFDA7F0;
                    gRodemBufPtr[0] = __repair_branch_temp_1;
                    LoadImage(&clearRectA, (__repair_branch_temp_1 + 0xF) & ~0xF);
                    DrawSync(0);
                    bgSetMode(0, 0);
                    gBgChangeFlag = 2;
                }
                break;
            case 1:
            {
                s32 *pSystemFlg = &gSystemFlg;
                gBgChangeFlag = 0;
                *pSystemFlg &= ~0x200;
            }
                break;
            }
        } else {
            s32 *pSystemFlg = &gSystemFlg;
            gBgChangeFlag = 0;
            *pSystemFlg &= ~0x200;
        }
    } else {
        u8 step = gVmWorkStep;
        if (step == 0) {
        } else if (step == 1) {
            s32 *pSystemFlg = &gSystemFlg[0];
            s32 flags = *pSystemFlg;
            flags &= 0xFFFF7FFF;
            *pSystemFlg = flags & ~0x200;
        }
    }
    vmWork[0x17]++;
}
