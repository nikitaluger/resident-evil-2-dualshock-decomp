extern s32 D_800AD304;
extern s32 D_800AD308[];
extern s32 D_800AD30C;
extern s32 D_800AD314;
extern s32 D_800AD31C;
extern void (*D_800AD328)(s32, s32);

void func_8008C6B4(void);

void func_8008C534(void) {
    s32 a0;

    D_800AD308[0] += D_800AD304 * 4;
    D_800AD30C -= 1;
    if (func_80085EA0(-1) > (D_800AD31C + 0x4B0)) {
        D_800AD30C = -1;
    }
    if ((D_800AD30C == 0) || (func_80085EA0(-1) > (D_800AD31C + 0x4B0))) {
        func_8008C6B4();
        if (D_800AD328 != NULL) {
            a0 = 2;
            if (D_800AD30C < 0) {
                a0 = 5;
            }
            D_800AD328(a0, D_800AD314);
        }
    }
}
