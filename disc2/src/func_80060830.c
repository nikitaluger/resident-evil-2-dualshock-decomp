/* identical to func_80060C78 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_80060750 (matched), with its names changed by decompdecomp */
typedef void (*FnA)(void *);
typedef void (*Fn3)(void *, s32, s32);
extern FnA D_800A86D8[];
extern Fn3 gEnemyMoveRoutines[];

void func_80060830(void *arg0, s32 arg1, s32 arg2) {
    D_800A86D8[((u8 *)arg0)[5]](arg0);
    gEnemyMoveRoutines[((u8 *)arg0)[5]](arg0, arg1, arg2);
}
