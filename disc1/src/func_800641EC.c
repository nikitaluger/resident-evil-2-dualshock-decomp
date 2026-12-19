/* identical to func_80063CEC (matched), with its names changed by decompdecomp */
typedef void (*FnA)(void *);
typedef void (*Fn3)(void *, s32, s32);

extern FnA D_800A8B98[];
extern Fn3 D_800A86AC[];

void updateCommonMotionRoutine(void *arg0, s32 arg1, s32 arg2);

void func_800641EC(void *arg0, s32 arg1, s32 arg2) {
    D_800A8B98[((u8 *)arg0)[5]](arg0);
    if (((u8 *)arg0)[5] == 0) {
        updateCommonMotionRoutine(arg0, arg1, arg2);
    } else {
        D_800A86AC[((u8 *)arg0)[5]](arg0, arg1, arg2);
    }
}
