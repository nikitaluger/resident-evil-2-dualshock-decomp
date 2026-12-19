typedef struct {
    /* 0x00 */ u8 pad00[0x02];
    /* 0x02 */ s8 f02;
    /* 0x03 */ u8 pad03;
    /* 0x04 */ u16 f04;
    /* 0x06 */ u8 pad06[0x0C];
    /* 0x12 */ u16 f12;
    /* 0x14 */ u16 f14;
    /* 0x16 */ u8 pad16[0x0A];
    /* 0x20 */ u8 f20;
    /* 0x21 */ u8 f21;
    /* 0x22 */ u8 pad22[0x22];
    /* 0x44 */ s16 f44;
    /* 0x46 */ s16 f46;
    /* 0x48 */ u8 pad48[0x28];
    /* 0x70 */ s32 *f70;
} S_func_8002373C;

s32 Rnd(void);
s32 updateEspCurrentAnim(void);
extern S_func_8002373C *gEspCurrent;

void func_8002373C(void) {
    s32 temp;

    updateEspCurrentAnim();
    gEspCurrent->f04 = (u16)(gEspCurrent->f04 + ((Rnd() % 5) << 9));
    gEspCurrent->f21 = (u8)(gEspCurrent->f21 + (Rnd() % 2));
    { u8 *tbl; tbl = (u8 *)gEspCurrent->f70 + gEspCurrent->f21 * 8; gEspCurrent->f20 = tbl[2]; }
    gEspCurrent->f44 = (s16)(gEspCurrent->f12 + ((Rnd() % 5) * 3));
    temp = Rnd();
    { S_func_8002373C *p; p = gEspCurrent; p->f02 = 4; p->f46 = (s16)(p->f14 + ((temp % 5) * 3)); }
}
