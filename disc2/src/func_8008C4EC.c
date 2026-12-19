/* identical to func_8008C534 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
extern s32 D_800AD2C0;
extern s32 D_800AD2C4[];
extern s32 D_800AD2C8;
extern s32 D_800AD2D0;
extern s32 D_800AD2D8;
extern void (*D_800AD2E4)(s32, s32);

void func_8008C66C(void);

void func_8008C4EC(void) {
    s32 a0;

    D_800AD2C4[0] += D_800AD2C0 * 4;
    D_800AD2C8 -= 1;
    if (func_80085E58(-1) > (D_800AD2D8 + 0x4B0)) {
        D_800AD2C8 = -1;
    }
    if ((D_800AD2C8 == 0) || (func_80085E58(-1) > (D_800AD2D8 + 0x4B0))) {
        func_8008C66C();
        if (D_800AD2E4 != NULL) {
            a0 = 2;
            if (D_800AD2C8 < 0) {
                a0 = 5;
            }
            D_800AD2E4(a0, D_800AD2D0);
        }
    }
}
