/* identical to func_800862F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct InterruptEnvironment {
    u16 interruptsInitialized;
    s16 inInterrupt;
    void (*handlers[11])(void);
    u16 enabledInterruptsMask;
};
extern struct InterruptEnvironment D_800ABC00;
extern volatile u16 *D_800ACC8C;
extern volatile u16 *D_800ACC90;
extern s32 D_800ACC98;
extern char D_80011F58[];
extern char D_80011F74[];
void func_8009572C(void);
void func_8009884C(void *, ...);
void func_800862B0(void) {
    int i;
    u16 mask;
    if (D_800ABC00.interruptsInitialized == 0) {
        func_8009884C(&D_80011F58, *D_800ACC8C);
        func_8009572C();
    }
    D_800ABC00.inInterrupt = 1;
    while ((mask = (D_800ABC00.enabledInterruptsMask & *D_800ACC8C) & *D_800ACC90) != 0) {
        for (i = 0; mask && i < 11; ++i, mask >>= 1) {
            if (mask & 1) {
                *D_800ACC8C = ~(1 << i);
                if (D_800ABC00.handlers[i]) {
                    D_800ABC00.handlers[i]();
                }
            }
        }
    }
    if (*D_800ACC8C & *D_800ACC90) {
        if (D_800ACC98++ > 0x800) {
            func_8009884C(&D_80011F74, *D_800ACC8C, *D_800ACC90);
            D_800ACC98 = 0;
            *D_800ACC8C = 0;
        }
    } else {
        D_800ACC98 = 0;
    }
    D_800ABC00.inInterrupt = 0;
    func_8009572C();
}
