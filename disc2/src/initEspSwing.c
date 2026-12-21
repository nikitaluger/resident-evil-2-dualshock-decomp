/* identical to func_80020510 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 randByte();
typedef struct {
    char pad0[0xC];
    s16 newSpeedX;         /* 0x0C: newly randomized horizontal swing speed */
    s16 swingTimer;        /* 0x0E: swing timer, counts down */
    s16 newSpeedY;         /* 0x10: newly randomized vertical swing speed */
    char pad12[0x22];
    s32 prevWorkSpeedX;    /* 0x34: backup of working speed X */
    u16 prevWorkSpeedY;    /* 0x38: backup of working speed Y */
    char pad3A[0x2];
    s32 workSpeedX;        /* 0x3C: current working speed X */
    u16 workSpeedY;        /* 0x40: current working speed Y */
    union { s8 amplitude; s16 phase; }; /* 0x42: swing amplitude / negated phase */
    char pad44[0x6];
    s16 swingThreshold;    /* 0x4A: negative timer value that re-triggers the swing */
} EspSwingWork;

extern EspSwingWork *gEspWork;

/** Re-randomizes the ESP swing motion each frame: sets new horizontal and
 * vertical swing speeds from the swing amplitude, restarts the swing timer,
 * flips the swing phase to its negation, backs up the current working speeds
 * into the previous-speed fields, and derives the negative timer threshold
 * that will re-trigger the next swing. */
void initEspSwing(void) {
    s16 temp_v0;
    s8 temp_a0;

    gEspWork->newSpeedX = (s16)(gEspWork->amplitude * ((randByte() % 70) + 0x32));
    gEspWork->newSpeedY = (s16)((temp_a0 = gEspWork->amplitude) * (randByte() % 50));
    temp_v0 = (s16)((randByte() % 20) + 0x28);
    gEspWork->swingTimer = temp_v0;
    gEspWork->phase = (s8)(gEspWork->amplitude * -1);
    gEspWork->prevWorkSpeedX = gEspWork->workSpeedX;
    gEspWork->prevWorkSpeedY = gEspWork->workSpeedY;
    gEspWork->swingThreshold = (s16)(-(temp_v0 * 3) / 10);
}
