/* identical to func_8008B8D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800AD210;
extern s32 D_800AD214[];
extern s32 D_800AD218;
extern s32 D_800AD22C;
extern s32 D_800AD230;

void func_8008B890(s32 arg0, u8 *arg1) {
    s32 mode0 = 0xC;
    s32 once_0;
    s32 *p = D_800AD214;

    if (p[0] == mode0) {
        p[0] = 0xD;
    }
join_0:
    if ((arg0 & 0xFF) == 2) {
        if (p[0] == 0xD) {
            if (!(*arg1 & 0x10)) {
                D_800AD210 = 2;
                p[0] = 0xE;
                D_800AD218 = 0x15;
                D_800AD230 += 1;
            }
        } else if (p[0] == 0xE) {
            if (p[1] == 0x15) {
                if (!(*arg1 & 0x10)) {
                    D_800AD210 = 2;
                    p[0] = 0xE;
                    p[1] = 0x16;
                    D_800AD22C = 0;
                }
            } else if (p[1] == 0x16) {
                if (*arg1 & 2) {
                    D_800AD210 = 2;
                    p[0] = 0xE;
                    p[1] = 0x17;
                } else if (D_800AD22C >= 0x12D) {
                    D_800AD210 = 3;
                }
            } else if (p[1] == 0x17) {
                D_800AD210 = 2;
                p[0] = 0xE;
                p[1] = 0x18;
            } else if (p[1] == 0x18) {
                if (*arg1 == 2) {
                    D_800AD210 = 1;
                    p[0] = 0xB;
                }
            }
        }
    } else if (*arg1 & 0x10) {
        D_800AD210 = 2;
        p[0] = mode0;
    }
    do { once_0 = 0; } while (0); if (once_0) goto join_0;
}
