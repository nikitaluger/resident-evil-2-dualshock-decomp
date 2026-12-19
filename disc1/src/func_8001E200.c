typedef struct {
    /* 0x00 */ u8 pad00[0x02];
    /* 0x02 */ u8 f02;
    /* 0x03 */ u8 f03;
    /* 0x04 */ u16 f04;
    /* 0x06 */ u8 pad06[0x05];
    /* 0x0B */ u8 f0B;
    /* 0x0C */ u8 pad0C[0x06];
    /* 0x12 */ u16 f12;
    /* 0x14 */ u16 f14;
    /* 0x16 */ u8 pad16[0x0A];
    /* 0x20 */ u8 f20;
    /* 0x21 */ u8 f21;
    /* 0x22 */ u8 pad22[0x0A];
    /* 0x2C */ u16 f2C;
    /* 0x2E */ u16 f2E;
    /* 0x30 */ u16 f30;
    /* 0x32 */ u8 pad32[0x12];
    /* 0x44 */ s16 f44;
    /* 0x46 */ s16 f46;
    /* 0x48 */ u8 pad48[0x28];
    /* 0x70 */ s32 *f70;
} S_func_8001E200;

s32 Rnd(void);
s32 func_8001DC30(void);
extern S_func_8001E200 *gEspCurrent;

void func_8001E200(void) {
    u8 t2;
    u8 t3;
    u8 tB;

    func_8001DC30();
    gEspCurrent->f04 = (u16)(gEspCurrent->f04 + ((Rnd() % 5) << 9));
    gEspCurrent->f21 = (u8)(gEspCurrent->f21 + (Rnd() % 2));
    { u8 *tbl; tbl = (u8 *)gEspCurrent->f70 + gEspCurrent->f21 * 8; gEspCurrent->f20 = tbl[2]; }
    t2 = gEspCurrent->f02;
    t3 = gEspCurrent->f03;
    tB = gEspCurrent->f0B;
    gEspCurrent->f2C = (u16)(gEspCurrent->f2C + (s8)t2);
    gEspCurrent->f2E = (u16)(gEspCurrent->f2E + (s8)t3);
    gEspCurrent->f30 = (u16)(gEspCurrent->f30 + (s8)tB);
    gEspCurrent->f44 = (s16)(gEspCurrent->f12 + ((Rnd() % 5) * 3));
    gEspCurrent->f46 = (s16)(gEspCurrent->f14 + ((Rnd() % 5) * 3));
}
