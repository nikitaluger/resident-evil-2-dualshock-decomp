s32 func_80095784();
s32 func_800957A4();
extern u16 gInterruptEnv[];
extern u16 D_800ABC76;
extern s32 D_800ABC78;
extern u16 *gIntStatusPtr;
extern u16 *gIntMaskPtr;
extern volatile s32 *D_800ACCD8;

u16 *func_80086634(void) {
    u16 *p = gInterruptEnv;
    volatile u16 *q;
    u16 *q0;
    volatile s32 *q8;
    u16 *ret;
    if (*p == 0) return NULL;
    func_800957A4();
    q = gIntMaskPtr;
    q0 = gIntStatusPtr;
    D_800ABC76 = *q;
    D_800ABC78 = *D_800ACCD8;
    *q = 0;
    *q0 = *q;
    q8 = D_800ACCD8;
    *q8 &= 0x77777777;
    func_80095784(q8);
    ret = p;
    *ret = 0;
    return ret;
}
