/* identical to func_8008B2FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008B194(s32 arg0, s8 *arg1);
typedef struct {
    s32 f0;
    u8 pad04[0x40];
    s32 f44;
} S_B2FC;
extern S_B2FC D_800AD1F4;
extern s32 D_800AD20C;
extern s32 D_800AD210;
extern s32 D_800AD214;
extern s32 D_800AD218;
extern s32 D_800AD21C;
extern u8 D_800AD228;
extern u8 D_800AD22A;
extern u8 D_800AD22B;
extern s32 D_800AD22C;
extern s32 D_800AD234;
extern s32 D_800AD2BC;
extern void (*volatile D_800C3EC0)(void);

void func_8008B2B4(void) {
    s8 sp10;

    if (D_800AD1F4.f44 > 0) {
        D_800AD1F4.f44 -= 1;
    }
    if (D_800AD234 > 0) {
        D_800AD234 -= 1;
    }
    if ((D_800AD210 != 1) && (D_800AD210 == 2) && (D_800AD214 != 0xB)) {
        if (D_800AD214 == 0xC) {
            if (D_800AD2BC != 0) {
                s8 *p10 = &sp10;
                sp10 = 0;
                if (D_800AD21C == 0) {
                    D_800AD20C = 0x20;
                    func_8008B194(0xE, p10);
                }
                D_800AD2BC = 0;
            } else {
                if (D_800AD21C == 0) {
                    D_800AD20C = 0x20;
                    func_8008B194(1, NULL);
                }
                D_800AD2BC = 1;
            }
        } else if (D_800AD214 == 0xD) {
            D_800AD2BC = 0;
            if (D_800AD21C == 0) {
                D_800AD20C = 0x20;
                func_8008B194(1, NULL);
            }
        } else if (D_800AD214 == 0xE) {
            if (D_800AD218 == 0x15) {
                if (D_800AD21C == 0) {
                    D_800AD20C = 0x20;
                    func_8008B194(1, NULL);
                }
            } else if (D_800AD218 == 0x16) {
                D_800AD22C += 1;
                if (D_800AD21C == 0) {
                    D_800AD20C = 0x20;
                    func_8008B194(1, NULL);
                }
            } else if (D_800AD218 == 0x17) {
                if (D_800AD21C == 0) {
                    D_800AD20C = 0x20;
                    func_8008B194(0x13, NULL);
                }
            } else if (D_800AD218 == 0x18) {
                if (D_800AD21C == 0) {
                    D_800AD20C = 0x20;
                    func_8008B194(1, NULL);
                }
            }
        } else if (D_800AD214 == 0xF) {
            if (D_800AD234 == 0) {
                D_800AD210 = 1;
                D_800AD214 = 0xB;
            }
        } else if (D_800AD214 == 0x10) {
            if (D_800AD228 != 0) {
                D_800AD210 = 1;
                D_800AD214 = 0xB;
            } else if (D_800AD21C == 0) {
                D_800AD20C = 0x20;
                func_8008B194(1, NULL);
            }
        } else if (D_800AD214 == 0x11) {
            if (D_800AD22A != 0) {
                D_800AD210 = 1;
                D_800AD214 = 0xB;
            } else if (D_800AD21C == 0) {
                D_800AD20C = 0x20;
                func_8008B194(1, NULL);
            }
        }
    }
    if ((D_800C3EC0 != NULL) && (D_800AD1F4.f0 != 0)) {
        D_800C3EC0();
    }
    if ((D_800AD210 == 1) && (D_800AD22B == 0) && (D_800AD21C == 0)) {
        D_800AD20C = 0x21;
        func_8008B194(1, NULL);
    }
}
