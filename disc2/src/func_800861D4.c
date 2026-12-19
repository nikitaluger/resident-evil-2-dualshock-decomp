/* identical to func_8008621C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800ABC00[];
extern u8 D_800ABC3C[];
extern u8 *D_800ACC88;
extern u16 *D_800ACC8C;
extern u16 *D_800ACC90;
extern volatile s32 *D_800ACC94;

void func_80086720(s32 *arg0, s32 arg1);
s32 func_800987EC(u16 *arg0);
void func_800862B0(void);
void func_8009574C(s32 *arg0);
void *func_8008674C(void);
void *func_80086874(void);
void func_80095674(void *arg0);
void func_8009576C(void);

void *func_800861D4(void) {
    u16 *p = D_800ABC00;
    volatile u16 *q;
    u16 *q0;

    if (*p == 0) {
        q0 = D_800ACC8C;
        q = D_800ACC90;
        *q = 0;
        *q0 = *q;
        *D_800ACC94 = 0x33333333;
        func_80086720((s32 *)p, 0x41A);
        if (func_800987EC(p + 0x1C) != 0) {
            func_800862B0();
        }
        *(s32 *)D_800ABC3C = (s32)(D_800ABC3C + 0xFDC);
        func_8009574C((s32 *)(D_800ABC3C - 4));
        *(s16 *)(D_800ABC3C - 0x3C) = 1;
        *(s32 *)(D_800ACC88 + 0x14) = (s32)func_8008674C();
        *(s32 *)(D_800ACC88 + 4) = (s32)func_80086874();
        func_80095674(D_800ACC88);
        func_8009576C();
        return D_800ABC3C - 0x3C;
    }
    return 0;
}
