s32 func_80095794();
s32 func_800957B4();
extern u16 gInterruptEnv[];
extern u16 D_800ABC76;
extern s32 D_800ABC78;
extern u16 *gIntMaskPtr;
extern volatile s32 *D_800ACCD8;

u16 *func_800866E0(void) {
    u16 *p = gInterruptEnv;
    u16 *q;
    if (*p != 0) return NULL;
    func_80095794(p + 0x1C);
    *p = 1;
    q = gIntMaskPtr;
    *q = D_800ABC76;
    *D_800ACCD8 = D_800ABC78;
    func_800957B4(q);
    return p;
}
