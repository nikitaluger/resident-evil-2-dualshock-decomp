/* identical to func_80062490 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
} Rec800CFC30;

extern Rec800CFC30 D_800CFBE8;

s32 func_80015614(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80015558(void *arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    s32 m0;
    s32 m4;
} Rec_arg0;

void func_80062468(Rec_arg0 *arg0) {
    if (func_80015614(arg0, D_800CFBE8.m0, D_800CFBE8.m8, 0x50) == 0) {
        arg0->m4 = 1;
        return;
    }
    func_80015558(arg0, D_800CFBE8.m0, D_800CFBE8.m8, 0x50);
}
