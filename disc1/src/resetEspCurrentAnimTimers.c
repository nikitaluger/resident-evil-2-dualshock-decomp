s32 Rnd(void);                          /* extern */
void updateEspCurrentAnimRand(void);     /* extern */
extern void *gEspCurrent;

/* The current ESP effect fields touched here (ESP_WORK layout). */
typedef struct {
    s8 pad00[0x1B];
    s8 animCount;   /* 0x1B */
    s8 pad1C[0x26];
    s16 animTimer;  /* 0x42 */
} EspAnimCurrent;

/**
 * Re-rolls the current ESP effect's animation: advances it to a random variant,
 * sets the animation counter to 2 and the animation timer to a random 10-13.
 */
void resetEspCurrentAnimTimers(void) {
    s32 rnd;

    updateEspCurrentAnimRand();
    ((EspAnimCurrent *)gEspCurrent)->animCount = 2;
    rnd = Rnd();
    ((EspAnimCurrent *)gEspCurrent)->animTimer = (s16) ((rnd % 4) + 0xA);
}
