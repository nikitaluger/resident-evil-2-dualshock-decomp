/* identical to func_80031D8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern S D_800D765C[3];
extern u8 *D_800D77DC;
s32 func_800956FC(s32 a, s32 b, s32 c);
s32 func_8009571C(s32 a);
s32 func_8009575C();
s32 func_8009576C();

void func_80031DA8(void) {
    S *p;
    u16 v;

    p = D_800D765C;
    do {
        do { D_800D77DC = (u8 *)p; } while (0);
        switch (p->state) {
        case 2:
            func_8009575C();
            p->f8 = func_800956FC(p->f4, p->f10, p->f44);
            func_8009576C();
            p->state = 0x7F;
            func_8009571C(p->f8);
            break;
        case 1:
            v = --p->timer;
            if ((s16)v <= 0) {
                p->state = 0x7F;
                func_8009571C(p->f8);
            }
            break;
        case 4:
            p->state = 0x7F;
            func_8009571C(p->f8);
            break;
        }
        p++;
    } while (p < D_800D765C + 3);
}
