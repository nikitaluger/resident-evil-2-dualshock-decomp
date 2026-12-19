/* identical to func_8009684C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad00[0x36];
    u8 f36;
    u8 pad37[5];
    u8 *f3C;
    u8 *f40;
    u8 f44;
    u8 f45;
} S9684CArg0;

typedef struct {
    vu8 data;
    u8 pad01[3];
    vu16 stat;
    u8 pad06[8];
    vu16 fE;
} S9684CSio;

extern S9684CSio *D_800C39BC;
extern volatile s32 *D_800C39B8;
extern s32 D_800CBBE4;
extern s32 D_800E8948;
s32 func_8009872C(void);

s32 func_80096804(S9684CArg0 *arg0, s32 arg1) {
    s32 temp;
    s16 var_a2;
    s32 mode;

    if (arg1 < 0) {
        temp = D_800C39BC->data;
        arg0->f44 = 0xFF;
        arg0->f45 = 1;
        *arg0->f40 = ~arg1;
        while ((D_800C39BC->stat & 1) == 0) {
        }
        while (func_8009872C() == 0) {
        }
        D_800C39BC->data = ~arg1;
    } else {
        var_a2 = 0x88;
        mode = *arg0->f3C;
        if ((mode >> 4) == 8) {
            if (arg0->f44 >= 9) {
                var_a2 = 0x22;
            }
        }
        D_800E8948 = 0x1AE;
        D_800CBBE4 = *(volatile u16 *)0x1F801120;
        while ((D_800C39BC->stat & 2) == 0) {
        }
        temp = D_800C39BC->data;
        D_800C39BC->fE = var_a2;
        while ((*D_800C39B8 & 0x80) == 0) {
            if (func_8009872C() != 0) {
                return -20;
            }
        }
        D_800C39BC->data = arg1;
        arg0->f45 += 1;
        *(arg0->f3C + arg0->f44) = temp;
        arg0->f44 += 1;
    }
    return temp;
}
