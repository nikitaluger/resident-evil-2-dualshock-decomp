typedef struct {
    s8 Routine0;     /* 0x00 */
    u8 pad01[3];
    u16 m04;         /* 0x04: scale factor, adjusted by the animation */
    u16 m06;         /* 0x06: scale factor, adjusted by the animation */
    u8 pad08[0x10];
    s16 Be_flg;      /* 0x18: effect active flag */
    u8 pad1A;
    s8 State;        /* 0x1B: scale step: 0 free, 1 shrink, 2 grow */
    u8 pad1C[0x26];
    s16 Timer;       /* 0x42: frames left in the current step */
} EspWork;

extern EspWork *gEspCurrent;
s32 Rnd(void);

/**
 * Per-frame scale update for the current ESP effect. While the grow step's timer
 * runs it expands the two scale factors, while the shrink step's timer runs it
 * contracts them; when a step's timer expires it moves on (grow -> shrink -> free)
 * and the shrink step gets a fresh 2-3 frame timer from Rnd(). Once the shrink
 * finishes the effect is marked free.
 */
void espScaleUpdate(void) {
    s8 state;
    EspWork *p;

    p = gEspCurrent;
    state = p->State;
    if (state == 1) goto shrinkStep;
    if (state < 2) {
        if (state == 0) goto freeStep;
        return;
    }
    if (state == 2) goto growStep;
    return;

freeStep:
    p->Routine0 = 0;
    p->Be_flg = 0;
    return;

shrinkStep:
    if (p->Timer != 0) {
        p->Timer--;
        p->m04 = (u16)((p->m04 * 0x370) / 1000);
        p->m06 = (u16)((p->m06 * 0x320) / 1000);
        return;
    }
    p->State = 0;
    return;

growStep:
    if (p->Timer != 0) {
        p->Timer--;
        p->m04 = (u16)((p->m04 * 0x3F2) / 1000);
        p->m06 = (u16)((p->m06 * 0x3EF) / 1000);
        return;
    }
    p->State = 1;
    gEspCurrent->Timer = (s16)((Rnd() % 2) + 2);
}
