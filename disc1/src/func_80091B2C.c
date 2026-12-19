extern s32 *D_800B27E4;
extern s32 *D_800B27E8;
extern volatile s32 *D_800B27EC;
extern s32 *gDmaDpcrReg;
void gpuResetTimeout(void);
s32 gpuCheckTimeout(void);

s32 func_80091B2C(s32 arg0, s32 arg1) {
    s32 v;

    *gDmaDpcrReg |= 0x08000000;
    *D_800B27EC = 0;
    v = (arg1 * 4) - 4;
    *D_800B27E4 = arg0 + v;
    *D_800B27E8 = arg1;
    *D_800B27EC = 0x11000002;
    gpuResetTimeout();
    if (*D_800B27EC & 0x01000000) {
        do {
            if (gpuCheckTimeout() != 0) {
                return -1;
            }
        } while (*D_800B27EC & 0x01000000);
    }
    return arg1;
}
