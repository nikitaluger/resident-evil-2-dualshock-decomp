/* identical to func_80090304 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_80012568[];
extern u8 D_800B26BE[];
extern u8 *D_800B26B4;
extern s32 (*D_800B26B8)(u8 *, s32);
void func_80092F00(u8 *arg0, s32 arg1, s32 arg2);

void func_800902BC(s32 arg0) {
    register u8 *p = D_800B26BE;
    u8 *q;
    s32 mode;

    if (*p >= 2) {
        D_800B26B8(D_80012568, arg0);
    }
    q = p + 0x6A;
    if (arg0 == 0) {
        func_80092F00(q, -1, 0x14);
    }
    register u8 *fp = D_800B26B4;
    mode = 0x03000001;
    if (arg0 != 0) {
        mode = 0x03000000;
    }
    (*(void (**)(s32))(fp + 0x10))(mode);
}
