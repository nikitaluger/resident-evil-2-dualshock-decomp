typedef struct {
    /* 0x00 */ u8 pad00[0x02];
    /* 0x02 */ s8 routine;      /* effect subroutine index */
    /* 0x03 */ u8 pad03;
    /* 0x04 */ u16 angle;       /* accumulated animation angle */
    /* 0x06 */ u8 pad06[0x0C];
    /* 0x12 */ u16 baseX;       /* base rotation X */
    /* 0x14 */ u16 baseY;       /* base rotation Y */
    /* 0x16 */ u8 pad16[0x0A];
    /* 0x20 */ u8 anmTime;      /* current animation frame time */
    /* 0x21 */ u8 anmCnt;       /* current animation frame */
    /* 0x22 */ u8 pad22[0x22];
    /* 0x44 */ s16 cdirX;       /* rotation X */
    /* 0x46 */ s16 cdirY;       /* rotation Y */
    /* 0x48 */ u8 pad48[0x28];
    /* 0x70 */ s32 *pAnmSeq;    /* animation sequence table */
} EspCurrentWork;

s32 Rnd(void);
s32 updateEspCurrentAnim(void);
extern EspCurrentWork *gEspCurrent;

/**
 * Advances the current ESP effect's animation: bumps the animation angle and
 * frame counter, refreshes the frame time from the animation sequence, and
 * re-aims the X/Y rotation from its base angles with a small random jitter.
 * Ends by switching the effect's subroutine to 4.
 */
void updateEspCurrentAngle(void) {
    s32 rndValue;

    updateEspCurrentAnim();
    gEspCurrent->angle = (u16)(gEspCurrent->angle + ((Rnd() % 5) << 9));
    gEspCurrent->anmCnt = (u8)(gEspCurrent->anmCnt + (Rnd() % 2));
    { u8 *sprTable; sprTable = (u8 *)gEspCurrent->pAnmSeq + gEspCurrent->anmCnt * 8; gEspCurrent->anmTime = sprTable[2]; }
    gEspCurrent->cdirX = (s16)(gEspCurrent->baseX + ((Rnd() % 5) * 3));
    rndValue = Rnd();
    { EspCurrentWork *p; p = gEspCurrent; p->routine = 4; p->cdirY = (s16)(p->baseY + ((rndValue % 5) * 3)); }
}
