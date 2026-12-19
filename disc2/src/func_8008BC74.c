/* identical to func_8008BCBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800AD1F4;
extern s32 D_800AD210;
extern s32 D_800AD214;
void func_8008835C(void);

void func_8008BC74(void) {
    D_800AD1F4 = 0;
    func_8008835C();
    if (D_800AD210 == 2) {
        s32 mode;

        mode = D_800AD214;
        if (mode == 0xB) {
            D_800AD210 = 1;
            D_800AD214 = mode;
        }
    }
}
