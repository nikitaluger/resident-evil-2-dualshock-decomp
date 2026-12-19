extern u16 gInterruptEnv[];
extern u8 D_800ABC80[];
extern u8 *D_800ACCCC;
extern u16 *gIntStatusPtr;
extern u16 *gIntMaskPtr;
extern volatile s32 *D_800ACCD8;

void func_80086768(s32 *arg0, s32 arg1);
s32 func_80098834(u16 *arg0);
void interruptDispatch(void);
void func_80095794(s32 *arg0);
void *func_80086794(void);
void *func_800868BC(void);
void func_800956BC(void *arg0);
void func_800957B4(void);

void *func_8008621C(void) {
    u16 *p = gInterruptEnv;
    volatile u16 *q;
    u16 *q0;

    if (*p == 0) {
        q0 = gIntStatusPtr;
        q = gIntMaskPtr;
        *q = 0;
        *q0 = *q;
        *D_800ACCD8 = 0x33333333;
        func_80086768((s32 *)p, 0x41A);
        if (func_80098834(p + 0x1C) != 0) {
            interruptDispatch();
        }
        *(s32 *)D_800ABC80 = (s32)(D_800ABC80 + 0xFDC);
        func_80095794((s32 *)(D_800ABC80 - 4));
        *(s16 *)(D_800ABC80 - 0x3C) = 1;
        *(s32 *)(D_800ACCCC + 0x14) = (s32)func_80086794();
        *(s32 *)(D_800ACCCC + 4) = (s32)func_800868BC();
        func_800956BC(D_800ACCCC);
        func_800957B4();
        return D_800ABC80 - 0x3C;
    }
    return 0;
}
