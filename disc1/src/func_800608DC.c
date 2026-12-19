/* identical to func_80060750 (matched), with its names changed by decompdecomp */
typedef void (*FnA)(void *);
typedef void (*Fn3)(void *, s32, s32);
extern FnA D_800A8754[];
extern Fn3 D_800A86AC[];

void func_800608DC(void *arg0, s32 arg1, s32 arg2) {
    D_800A8754[((u8 *)arg0)[5]](arg0);
    D_800A86AC[((u8 *)arg0)[5]](arg0, arg1, arg2);
}
