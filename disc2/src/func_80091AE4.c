/* identical to func_80091B2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *D_800B27A0;
extern s32 *D_800B27A4;
extern volatile s32 *D_800B27A8;
extern s32 *D_800B27AC;
void func_80092C84(void);
s32 func_80092CB8(void);

s32 func_80091AE4(s32 arg0, s32 arg1) {
    s32 v;

    *D_800B27AC |= 0x08000000;
    *D_800B27A8 = 0;
    v = (arg1 * 4) - 4;
    *D_800B27A0 = arg0 + v;
    *D_800B27A4 = arg1;
    *D_800B27A8 = 0x11000002;
    func_80092C84();
    if (*D_800B27A8 & 0x01000000) {
        do {
            if (func_80092CB8() != 0) {
                return -1;
            }
        } while (*D_800B27A8 & 0x01000000);
    }
    return arg1;
}
