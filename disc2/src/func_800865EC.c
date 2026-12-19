/* identical to func_80086634 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8009573C();
s32 func_8009575C();
extern u16 D_800ABC00[];
extern u16 D_800ABC32;
extern s32 D_800ABC34;
extern u16 *D_800ACC8C;
extern u16 *D_800ACC90;
extern volatile s32 *D_800ACC94;

u16 *func_800865EC(void) {
    u16 *p = D_800ABC00;
    volatile u16 *q;
    u16 *q0;
    volatile s32 *q8;
    u16 *ret;
    if (*p == 0) return NULL;
    func_8009575C();
    q = D_800ACC90;
    q0 = D_800ACC8C;
    D_800ABC32 = *q;
    D_800ABC34 = *D_800ACC94;
    *q = 0;
    *q0 = *q;
    q8 = D_800ACC94;
    *q8 &= 0x77777777;
    func_8009573C(q8);
    ret = p;
    *ret = 0;
    return ret;
}
