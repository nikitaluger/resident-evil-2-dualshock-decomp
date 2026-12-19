extern s32 D_800AD238;
extern s32 cdMode;
extern s32 cdPhase;
void func_800883A4(void);

void func_8008BCBC(void) {
    D_800AD238 = 0;
    func_800883A4();
    if (cdMode == 2) {
        s32 mode;

        mode = cdPhase;
        if (mode == 0xB) {
            cdMode = 1;
            cdPhase = mode;
        }
    }
}
