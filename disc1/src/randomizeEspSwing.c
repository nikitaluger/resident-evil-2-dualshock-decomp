s32 Rnd();

/* Partial view of the current ESP work object (same layout as ESP_WORK in
 * updateEspEffect): 0x0C..0x12 swing speeds and countdown, 0x34..0x39 the
 * current position, 0x3C..0x41 the position being moved toward, 0x42 the
 * swing value and 0x4A the countdown limit. */
typedef struct {
    char pad0[0xC];
    s16 speedX;      /* 0x0C: randomized from swing */
    s16 timer;       /* 0x0E: countdown */
    s16 speedY;      /* 0x10: randomized from swing */
    char pad12[0x22];
    s32 posXY;       /* 0x34: X/Y of the current position */
    u16 posZ;        /* 0x38: Z of the current position */
    char pad3A[0x2];
    s32 targetXY;    /* 0x3C: X/Y of the target position */
    u16 targetZ;     /* 0x40: Z of the target position */
    union { s8 swing; s16 swingW; }; /* 0x42 */
    char pad44[0x6];
    s16 limit;       /* 0x4A: negative threshold derived from the timer */
} EspWork;

extern EspWork *gEspCurrent;

/**
 * Re-seeds the current ESP effect's swing: randomizes the X/Y swing speeds and
 * the countdown timer, flips the swing value, snaps the current position to the
 * target position and derives the countdown limit from the new timer.
 */
void randomizeEspSwing(void) {
    s16 newTimer;
    s8 swingValue;

    gEspCurrent->speedX = (s16)(gEspCurrent->swing * ((Rnd() % 70) + 0x32));
    gEspCurrent->speedY = (s16)((swingValue = gEspCurrent->swing) * (Rnd() % 50));
    newTimer = (s16)((Rnd() % 20) + 0x28);
    gEspCurrent->timer = newTimer;
    gEspCurrent->swingW = (s8)(gEspCurrent->swing * -1);
    gEspCurrent->posXY = gEspCurrent->targetXY;
    gEspCurrent->posZ = gEspCurrent->targetZ;
    gEspCurrent->limit = (s16)(-(newTimer * 3) / 10);
}
