/* identical to func_8006432C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_80063CEC (matched), with its names changed by decompdecomp */
typedef void (*FnA)(void *);
typedef void (*Fn3)(void *, s32, s32);

extern FnA D_800A8B8C[];
extern Fn3 gEnemyMoveRoutines[];

void updateCommonMotionRoutine(void *arg0, s32 arg1, s32 arg2);

void func_80064264(void *arg0, s32 arg1, s32 arg2) {
    D_800A8B8C[((u8 *)arg0)[5]](arg0);
    if (((u8 *)arg0)[5] == 0) {
        updateCommonMotionRoutine(arg0, arg1, arg2);
    } else {
        gEnemyMoveRoutines[((u8 *)arg0)[5]](arg0, arg1, arg2);
    }
}
