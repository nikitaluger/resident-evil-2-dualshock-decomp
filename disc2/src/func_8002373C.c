/* identical to func_8002373C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80015FE8(void);
s32 func_8001DC30(void);
extern S_func_8002373C *D_800DCB88;

void func_8002373C(void) {
    s32 temp;

    func_8001DC30();
    D_800DCB88->f04 = (u16)(D_800DCB88->f04 + ((func_80015FE8() % 5) << 9));
    D_800DCB88->f21 = (u8)(D_800DCB88->f21 + (func_80015FE8() % 2));
    { u8 *tbl; tbl = (u8 *)D_800DCB88->f70 + D_800DCB88->f21 * 8; D_800DCB88->f20 = tbl[2]; }
    D_800DCB88->f44 = (s16)(D_800DCB88->f12 + ((func_80015FE8() % 5) * 3));
    temp = func_80015FE8();
    { S_func_8002373C *p; p = D_800DCB88; p->f02 = 4; p->f46 = (s16)(p->f14 + ((temp % 5) * 3)); }
}
