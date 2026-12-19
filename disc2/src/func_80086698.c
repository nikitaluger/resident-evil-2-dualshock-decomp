/* identical to func_800866E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8009574C();
s32 func_8009576C();
extern u16 D_800ABC00[];
extern u16 D_800ABC32;
extern s32 D_800ABC34;
extern u16 *D_800ACC90;
extern volatile s32 *D_800ACC94;

u16 *func_80086698(void) {
    u16 *p = D_800ABC00;
    u16 *q;
    if (*p != 0) return NULL;
    func_8009574C(p + 0x1C);
    *p = 1;
    q = D_800ACC90;
    *q = D_800ABC32;
    *D_800ACC94 = D_800ABC34;
    func_8009576C(q);
    return p;
}
