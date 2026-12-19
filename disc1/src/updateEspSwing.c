s32 Rnd(void);
typedef struct {
    char pad0[0xC];
    s16 speedX;       /* 0x0C: randomized from swing on every flip */
    s16 timer;        /* 0x0E: counts down; flip when it drops below limit */
    s16 speedY;       /* 0x10: randomized from swing on every flip */
    u16 phase;        /* 0x12: 1 = armed to flip, 0 = waiting to re-arm */
    char pad14[0x2E];
    union { s8 swing; s16 swingW; };
    char pad44[0x6];
    s16 limit;        /* 0x4A: negative threshold derived from the timer */
} EspSwing;

extern EspSwing *gEspCurrent;

/** Ping-pong oscillator for the current ESP work object. In the armed phase
 * (phase != 0), once the countdown timer falls below its negative limit it
 * re-randomizes the two swing speeds from the swing value, negates the swing,
 * resets the timer and recomputes the limit; in the idle phase (phase == 0)
 * it re-arms the flip as soon as the timer reaches zero. */
void updateEspSwing(void) {
    s16 nextTimer;
    s8 swingValue;

    if (gEspCurrent->phase != 0) {
        if (gEspCurrent->timer < gEspCurrent->limit) {
            gEspCurrent->speedX = (s16)(gEspCurrent->swing * ((Rnd() % 70) + 0x32));
            gEspCurrent->speedY = (s16)((swingValue = gEspCurrent->swing) * (Rnd() % 50));
            nextTimer = (s16)((Rnd() % 20) + 0x28);
            gEspCurrent->phase = 0;
            gEspCurrent->timer = nextTimer;
            gEspCurrent->swingW = (s8)(gEspCurrent->swing * -1);
            gEspCurrent->limit = (s16)(-(nextTimer * 3) / 10);
        }
    } else if (gEspCurrent->timer <= 0) {
        gEspCurrent->phase = 1;
    }
}
