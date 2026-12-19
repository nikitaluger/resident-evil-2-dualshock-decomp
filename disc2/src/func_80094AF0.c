/* identical to func_80094B38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *D_800B28F4;
extern volatile s32 *D_800B2900;
extern volatile s32 *D_800B2920;
extern s32 D_800B27DC;
extern s32 D_800B2860;
extern s32 D_800127F8;
void func_80094BEC(s32 *arg0, u32 arg1);
s32 func_8009884C(s32 *arg0, s32 arg1);

void func_80094AF0(s32 arg0) {
    switch (arg0) {
        case 0: {
            s32 *p;
            u32 n;
            *D_800B2920 = 0x80000000;
            *D_800B28F4 = 0;
            p = &D_800B27DC;
            *D_800B2900 = 0;
            n = 0x20;
            *D_800B2920 = 0x60000000;
            func_80094BEC(p, n);
            func_80094BEC(&D_800B2860, 0x20U);
        }
            return;
        case 1: {
            s32 temp;

            *D_800B2920 = 0x80000000;
            *D_800B28F4 = 0;
            *D_800B2900 = 0;
            temp = *D_800B2900;
            *D_800B2920 = 0x60000000;
            return;
        }
    }
    func_8009884C(&D_800127F8, arg0);
}
