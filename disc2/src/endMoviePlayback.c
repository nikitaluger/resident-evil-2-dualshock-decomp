typedef struct { s16 f0; s16 f2; s16 f4; s16 f6; } Rect8;
void setupGpuPrimitive(Rect8 *arg0, s32 arg1);
void prepareSpritePrimitive(s32 arg0);
s32 bgSetMode(s32 arg0, s32 arg1);
extern Rect8 movieImageRect0;
extern Rect8 movieImageRect1;
extern s32 gWorkAllocPtr[];
extern s32 gSysFlag[];
extern u16 movieAttribute;
extern u16 movieIsRgb24;
extern u8 gMovieWork[];
extern u8 movieRestoreStep;
extern s8 gBgChangeFlag;

/**
 * Movie-end cleanup, run once per frame after playback stops. For a movie that was drawn over the game
 * it re-uploads the saved VRAM image areas from the movie image buffer, restores the room background
 * and requests a background redraw; otherwise it just clears the movie flags. Each call advances the
 * restore step kept in gMovieWork.
 */
void endMoviePlayback(void) {
    Rect8 imageRect0;
    Rect8 imageRect1;
    u8 *pMovieWork;
    s32 temp;

    imageRect0 = movieImageRect0;
    imageRect1 = movieImageRect1;
    pMovieWork = gMovieWork;
    if (movieAttribute & 8) {
        if (movieIsRgb24 != 0) {
            switch (movieRestoreStep) {
            case 0:
                if (movieAttribute & 4) {
s32 __repair_branch_temp_0;

                    s32 *pImageBuf = &gWorkAllocPtr[0];
                    __repair_branch_temp_0 = (*pImageBuf - 0x3C10 + 0xF) & ~0xF;
                    *pImageBuf -= 0x3C10;
                    setupGpuPrimitive(&imageRect1, __repair_branch_temp_0);
                    __repair_branch_temp_0 = *pImageBuf + 0xFFFED3F0;
                    *(s32 *)&imageRect0.f4 = 0xF000A0;
                    *pImageBuf = __repair_branch_temp_0;
                    setupGpuPrimitive(&imageRect0, (__repair_branch_temp_0 + 0xF) & ~0xF);
                    prepareSpritePrimitive(0);
                    bgSetMode(0, 0);
                    gBgChangeFlag = 1;
                } else {
s32 __repair_branch_temp_1;

                    __repair_branch_temp_1 = gWorkAllocPtr[0] + 0xFFFDA7F0;
                    gWorkAllocPtr[0] = __repair_branch_temp_1;
                    setupGpuPrimitive(&imageRect0, (__repair_branch_temp_1 + 0xF) & ~0xF);
                    prepareSpritePrimitive(0);
                    bgSetMode(0, 0);
                    gBgChangeFlag = 2;
                }
                break;
            case 1:
            {
                s32 *pSysFlag = &gSysFlag;
                gBgChangeFlag = 0;
                *pSysFlag &= ~0x200;
            }
                break;
            }
        } else {
            s32 *pSysFlag = &gSysFlag;
            gBgChangeFlag = 0;
            *pSysFlag &= ~0x200;
        }
    } else {
        u8 restoreStep = movieRestoreStep;
        if (restoreStep == 0) {
        } else if (restoreStep == 1) {
            s32 *pSysFlag = &gSysFlag[0];
            s32 sysFlag = *pSysFlag;
            sysFlag &= 0xFFFF7FFF;
            *pSysFlag = sysFlag & ~0x200;
        }
    }
    pMovieWork[0x17]++;
}
