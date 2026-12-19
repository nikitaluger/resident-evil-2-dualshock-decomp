typedef struct {
    u16 state;
    u16 timer;
    s32 f4;
    s32 f8;
    u8 padC[4];
    s32 f10;
    u8 pad14[0x30];
    s32 f44;
    u8 pad48[0x38];
} S;

extern S D_800D76A4[3];
extern u8 *D_800D7824;
s32 func_80095744(s32 a, s32 b, s32 c);
s32 func_80095764(s32 a);
s32 func_800957A4();
s32 func_800957B4();

void func_80031D8C(void) {
    S *p;
    u16 v;

    p = D_800D76A4;
    do {
        do { D_800D7824 = (u8 *)p; } while (0);
        switch (p->state) {
        case 2:
            func_800957A4();
            p->f8 = func_80095744(p->f4, p->f10, p->f44);
            func_800957B4();
            p->state = 0x7F;
            func_80095764(p->f8);
            break;
        case 1:
            v = --p->timer;
            if ((s16)v <= 0) {
                p->state = 0x7F;
                func_80095764(p->f8);
            }
            break;
        case 4:
            p->state = 0x7F;
            func_80095764(p->f8);
            break;
        }
        p++;
    } while (p < D_800D76A4 + 3);
}
