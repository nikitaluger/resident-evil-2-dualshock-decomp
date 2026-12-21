/* identical to func_800864E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gInterruptFlags[];
extern u16 gInterruptEnableMask;
extern u16 *gInterruptMaskReg;

void syscallB0(s32 arg0, s32 *arg1);
void syscallC0(s32 arg0, s32 arg1);

/* Sets or clears the interrupt flag at index arg0, updates the mask register,
 * dispatches syscallB0/syscallC0 for channels 0-6, and returns the previous flag value. */
s32 setInterruptFlag(s32 arg0, s32 arg1) {
    s32 *base = (s32 *)((u32)gInterruptFlags + (arg0 & ~arg0));
    s32 *entry = (s32 *)((arg0 << 2) + (int)base);
    s32 old = *entry;
    if (arg1 != old && ((u16 *)base)[-2] != 0) {
        u16 *p = gInterruptMaskReg;
        u16 val = *p;
        s32 s3;
        *p = 0;
        s3 = val;
        if (arg1 != 0) {
            s3 |= 1 << arg0;
            *entry = arg1;
            ((u16 *)base)[0x16] |= 1 << arg0;
        } else {
            *entry = 0;
            s3 &= ~(1 << arg0);
            gInterruptEnableMask &= ~(1 << arg0);
        }
        if (arg0 == 0) {
            s32 z = (arg1 == 0);
            syscallB0(z, base);
            syscallC0(3, z);
        }
        if (arg0 == 4) {
            syscallC0(0, arg1 == 0);
        }
        if (arg0 == 5) {
            syscallC0(1, arg1 == 0);
        }
        if (arg0 == 6) {
            syscallC0(2, arg1 == 0);
        }
        *gInterruptMaskReg = s3;
    }
    return old;
}
