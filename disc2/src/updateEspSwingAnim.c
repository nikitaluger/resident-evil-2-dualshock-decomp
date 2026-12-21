/* identical to updateEspSwingAnim in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 randByte(void);
s32 espAdvanceFrame(void);
extern S_func_8002373C *gEspWork;

/* Advances the ESP swing animation: shifts angle fields, copies the next swing phase from its animation table, and sets the duration */ void updateEspSwingAnim(void) {
    s32 temp;

    espAdvanceFrame();
    gEspWork->f04 = (u16)(gEspWork->f04 + ((randByte() % 5) << 9));
    gEspWork->f21 = (u8)(gEspWork->f21 + (randByte() % 2));
    { u8 *tbl; tbl = (u8 *)gEspWork->f70 + gEspWork->f21 * 8; gEspWork->f20 = tbl[2]; }
    gEspWork->f44 = (s16)(gEspWork->f12 + ((randByte() % 5) * 3));
    temp = randByte();
    { S_func_8002373C *p; p = gEspWork; p->f02 = 4; p->f46 = (s16)(p->f14 + ((temp % 5) * 3)); }
}
