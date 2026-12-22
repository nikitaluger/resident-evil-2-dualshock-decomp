/* Movie playback state, fields of Vm_work at 0x800D7670:
 * gVmRno is Vm_work.Rno (+0x10), the step routine to run next;
 * gVmMovieWidth is Vm_work.Movie_w (+0x12), the current frame width;
 * gVmFrame is Vm_work.Frame (+0x18), frames shown so far.
 * gVmRno stays an array because the target keeps its address in a register
 * for the whole loop; it is still the single byte at 0x800D7680. */
extern u8 gVmRno[];
extern s32 gSystemFlg;
extern void *gVmStepFuncs[];

/* View of a PSX DISPENV starting at disp.w: gMovieDispEnv is
 * Main.Db[0].Disp.disp.w, and each DBUF entry is 0x98 bytes, one per
 * double buffer. */
typedef struct {
    u16 width;            /* +0x00: DISPENV.disp.w */
    u16 height;           /* +0x02: DISPENV.disp.h */
    s16 screenX, screenY; /* +0x04: DISPENV.screen.x/y */
    s16 screenW, screenH; /* +0x08: DISPENV.screen.w/h */
    u8 isinter;           /* +0x0C: DISPENV.isinter */
    u8 isrgb24;           /* +0x0D: DISPENV.isrgb24 */
    u8 pad0E[0x98 - 0x0E];
} Efb40;
extern Efb40 gMovieDispEnv[];

/**
 * Drives movie (FMV) playback for this frame. While the movie routine index
 * (Vm_work.Rno) is below 2, it calls that routine through gVmStepFuncs:
 * updateMovieStreamStep starts the stream, displayFrameUpdate shows frames.
 * When a frame is ready (SYS_MOVIE_UPDATE set in System_flg), it copies the
 * movie width and RGB24 flag into the hidden display buffer, and after a frame
 * has been shown it swaps the double buffer. Called by
 * drawBackgroundAndSwapBuffers while SYS_MOVIE is set.
 */
void updateMoviePlayback(void) {
    u8 *pVmWork;
    u8 *pSystemFlg;
    void **pStepFunc;

    pVmWork = gVmRno;
    pStepFunc = gVmStepFuncs;
    pSystemFlg = (u8 *)&gSystemFlg;
    do {
        ((void (*)(void))pStepFunc[*pVmWork])();
        if (*(s32 *)pSystemFlg & 0x8000) {
            gMovieDispEnv[*(u8 *)(pSystemFlg - 0x1594) ^ 1].isrgb24 = *(u16 *)(pSystemFlg + 0x46C4);
            gMovieDispEnv[*(u8 *)(pSystemFlg - 0x1594) ^ 1].width = *(u16 *)(pVmWork + 2);
        }
        if (*(u16 *)(pVmWork + 8) != 0) {
            *(u8 *)(pSystemFlg - 0x1594) ^= 1;
        }
    } while (*pVmWork < 2);
}
