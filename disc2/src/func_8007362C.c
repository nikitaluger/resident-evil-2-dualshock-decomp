/* identical to func_80073674 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad0[0xD];
    u8 Icursol_sub;
    u8 padE[0x14];
    s8 X1;
    s8 Y1;
    u8 pad24[6];
    u8 blink_timer1;
    u8 blink_sw1;
    u8 pad2C[8];
    s16 Itemlist_pos_x;
    s16 Itemlist_pos_y;
} STATUS;

typedef struct {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    u16 w;
    u16 h;
    u8 u0;
    u8 v0;
    u16 clut;
} SPRT;

extern STATUS D_800D5BA8;
extern s16 D_800AAE38[][2];
extern u8 D_800CE598[];
extern u8 D_800D6A88[];
void func_8008F8D0(void *, void *);

void func_8007362C(u32 type) {
    SPRT *sp;
    u32 *ot;
    STATUS *pSt;
    s32 x;
    s32 y;
    u32 i;
    u32 blink;
    u32 im;

    sp = (SPRT *) 0x8019BD00;
    i = 2;
    ot = (u32 *) ((D_800CE598[0] << 5) + (D_800CE598 - 0x23F0));
    pSt = &D_800D5BA8;
    x = pSt->Itemlist_pos_x + pSt->X1;
    y = pSt->Itemlist_pos_y + pSt->Y1;
    type *= 3;
    if (pSt->blink_sw1 != 0) {
        if (pSt->blink_timer1 < 0x46) {
            pSt->blink_sw1 = 0;
        }
        blink = pSt->blink_timer1 - 3;
    } else {
        if (pSt->blink_timer1 > 0x7C) {
            pSt->blink_sw1 = 1;
        }
        blink = pSt->blink_timer1 + 3;
    }
    { extern u8 D_800D5BD2; D_800D5BD2 = blink; }
    im = pSt->Icursol_sub;
    if (im == 10) {
        x += 0x28;
        y -= 0x26;
    } else {
        x += (im & 1) * 0x28;
        y += (im >> 1) * 0x1E;
    }
    if (D_800CE598[0] != 0) {
        sp++;
    }
    do {
        i--;
        sp->x0 = D_800AAE38[i + type][0] + x;
        sp->y0 = D_800AAE38[i + type][1] + y;
        sp->r0 = pSt->blink_timer1;
        sp->g0 = pSt->blink_timer1;
        sp->b0 = pSt->blink_timer1;
        func_8008F8D0(ot, sp);
        sp += 2;
    } while (i != 0);
    func_8008F8D0(ot, (void *) ((D_800CE598[0] * 0xC) + D_800D6A88));
}
