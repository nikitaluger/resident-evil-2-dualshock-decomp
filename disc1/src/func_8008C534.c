extern s32 gDsReadBlockSize;
extern s32 gDsReadPtr[];
extern s32 gDsReadBlockCount;
extern s32 gDsReadCallbackArg;
extern s32 gDsReadStartTick;
extern void (*gDsReadCallback)(s32, s32);

void dsReadFinish(void);

void func_8008C534(void) {
    s32 a0;

    gDsReadPtr[0] += gDsReadBlockSize * 4;
    gDsReadBlockCount -= 1;
    if (func_80085EA0(-1) > (gDsReadStartTick + 0x4B0)) {
        gDsReadBlockCount = -1;
    }
    if ((gDsReadBlockCount == 0) || (func_80085EA0(-1) > (gDsReadStartTick + 0x4B0))) {
        dsReadFinish();
        if (gDsReadCallback != NULL) {
            a0 = 2;
            if (gDsReadBlockCount < 0) {
                a0 = 5;
            }
            gDsReadCallback(a0, gDsReadCallbackArg);
        }
    }
}
