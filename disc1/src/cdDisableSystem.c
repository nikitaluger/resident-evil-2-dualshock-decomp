extern s32 D_800AD238;
extern s32 cdMode;
extern s32 cdPhase;
void cdReset(void);

void cdDisableSystem(void) {
    D_800AD238 = 0;
    cdReset();
    if (cdMode == 2) {
        s32 mode;

        mode = cdPhase;
        if (mode == 0xB) {
            cdMode = 1;
            cdPhase = mode;
        }
    }
}
