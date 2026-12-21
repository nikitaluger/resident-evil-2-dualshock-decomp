s32 randByte(void);

/* ESP swing-motion work record: a countdown timer drives a swing whose speeds
 * are re-randomized at every turn-around. */
typedef struct {
    char pad0[0xC];
    s16 speedX;       /* 0x0C: horizontal swing speed */
    s16 timer;        /* 0x0E: swing timer, runs down through negative values */
    s16 speedY;       /* 0x10: vertical swing speed */
    u16 running;      /* 0x12: motion is running */
    char pad14[0x2E];
    union { s8 amplitude; s16 phase; }; /* 0x42: swing amplitude and its negation */
    char pad44[0x6];
    s16 threshold;    /* 0x4A: negative timer value that triggers a new swing */
} EspSwingWork;

extern EspSwingWork *gEspWork;

/** Updates the swing motion of an ESP special effect. While the motion is
 *  running it waits until the timer passes the negative threshold, then
 *  re-randomizes the swing speeds from the amplitude, restarts the timer,
 *  flips the swing phase and derives the next threshold; once stopped it
 *  re-arms the motion when the timer has run out. */
void updateEspSwing(void) {
    s16 nextTimer;
    s8 swingAmp;

    if (gEspWork->running != 0) {
        if (gEspWork->timer < gEspWork->threshold) {
            gEspWork->speedX = (s16)(gEspWork->amplitude * ((randByte() % 70) + 0x32));
            gEspWork->speedY = (s16)((swingAmp = gEspWork->amplitude) * (randByte() % 50));
            nextTimer = (s16)((randByte() % 20) + 0x28);
            gEspWork->running = 0;
            gEspWork->timer = nextTimer;
            gEspWork->phase = (s8)(gEspWork->amplitude * -1);
            gEspWork->threshold = (s16)(-(nextTimer * 3) / 10);
        }
    } else if (gEspWork->timer <= 0) {
        gEspWork->running = 1;
    }
}
