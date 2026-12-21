/* identical to espPulseUpdate in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s8 f00;
    u8 pad01[3];
    u16 scaleX;
    u16 scaleY;
    u8 pad08[0x10];
    s16 f18;
    s8 f1A;
    s8 state;
    u8 pad1C[0x26];
    s16 timer;
} Obj;

extern Obj *gEspWork;
s32 randByte(void);

/**
 * Pulses an ESP effect's size: in state 1 the two scale factors shrink each frame
 * while the timer runs, in state 2 they grow, and state 0 resets the effect.  When
 * a timer expires the state changes; entering state 1 arms a new random 2-3 frame
 * timer.
 */
void espPulseUpdate(void) {
    s8 temp_v1;
    Obj *p;

    p = gEspWork;
    temp_v1 = p->state;
    if (temp_v1 == 1) goto case1;
    if (temp_v1 < 2) {
        if (temp_v1 == 0) goto case0;
        return;
    }
    if (temp_v1 == 2) goto case2;
    return;

case0:
    p->f00 = 0;
    p->f18 = 0;
    return;

case1:
    if (p->timer != 0) {
        p->timer--;
        p->scaleX = (u16)((p->scaleX * 0x370) / 1000);
        p->scaleY = (u16)((p->scaleY * 0x320) / 1000);
        return;
    }
    p->state = 0;
    return;

case2:
    if (p->timer != 0) {
        p->timer--;
        p->scaleX = (u16)((p->scaleX * 0x3F2) / 1000);
        p->scaleY = (u16)((p->scaleY * 0x3EF) / 1000);
        return;
    }
    p->state = 1;
    gEspWork->timer = (s16)((randByte() % 2) + 2);
}
