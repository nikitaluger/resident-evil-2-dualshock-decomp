/* identical to func_8008AD6C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800C3D50[];
extern s8 D_800C3D54;
extern s32 D_800C3D60[];
extern s8 D_800C3D64;
extern void (*D_800DCC64)(s32 arg0, u8 *arg1);
void func_80089BE4(s32 arg0);
void func_8008C890(void);
void func_8008BD40(u8 *arg0, u8 *arg1);

void func_8008AD24(s32 arg0_in, u8 *arg1) {
    s32 arg0;
    s32 *p;
    u8 *var_a0;
    arg0 = arg0_in;

    if ((arg0 & 0xFF) == 5) {
        if (*arg1 & 0x10) {
            func_80089BE4(5);
            func_8008C890();
        }
    }
    if ((arg0 & 0xFF) != 4) {
        if ((arg0 & 0xFF) < 5) {
            if ((arg0 & 0xFF) == 1) {
                goto block_9;
            }
        } else if ((arg0 & 0xFF) == 5) {
block_9:
            p = &D_800C3D50;
            var_a0 = (u8 *)p + 5;
            *p = 1;
            D_800C3D54 = arg0;
            func_8008BD40(var_a0, arg1);
        }
    } else {
        p = &D_800C3D60;
        var_a0 = (u8 *)p + 5;
        *p = 1;
        D_800C3D64 = arg0;
        func_8008BD40(var_a0, arg1);
    }
    if (D_800DCC64 != NULL) {
        D_800DCC64(arg0 & 0xFF, arg1);
    }
}
