/* identical to func_80032340 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 movieState[];
extern s32 gSysFlag;
extern void *gMovieStateRoutines[];
typedef struct { u16 f0; u8 pad2[11]; u8 fD; u8 padE[0x98 - 0xE]; } Efb40;
extern Efb40 gEfb40Frames[];

/* Runs the movie playback state machine (states 0-1), dispatching each state's routine and mirroring movie offsets into the Efb40 buffers when the system flag bit 0x8000 is set. */ void updateMovieStateMachine(void) {
    u8 *movieStatePtr;
    u8 *sysFlagPtr;
    void **stateRoutines;

    movieStatePtr = movieState;
    stateRoutines = gMovieStateRoutines;
    sysFlagPtr = (u8 *)&gSysFlag;
    do {
        ((void (*)(void))stateRoutines[*movieStatePtr])();
        if (*(s32 *)sysFlagPtr & 0x8000) {
            gEfb40Frames[*(u8 *)(sysFlagPtr - 0x1594) ^ 1].fD = *(u16 *)(sysFlagPtr + 0x46C4);
            gEfb40Frames[*(u8 *)(sysFlagPtr - 0x1594) ^ 1].f0 = *(u16 *)(movieStatePtr + 2);
        }
        if (*(u16 *)(movieStatePtr + 8) != 0) {
            *(u8 *)(sysFlagPtr - 0x1594) ^= 1;
        }
    } while (*movieStatePtr < 2);
}
