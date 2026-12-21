/* identical to func_80031E80 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800A2074[];
extern s32 D_800A2078[];
extern s32 *D_800A207C[];
extern char D_80010AD0[];

s32 cdReadSectors(s32, s32, s32, char *);
void func_80031F88(s32, s32);

s32 func_80031E9C(s32 arg0, s32 arg1) {
    s32 temp = cdReadSectors(D_800A2074[arg1 * 3], *D_800A207C[arg1 * 3], 0, D_80010AD0);
    func_80031F88(arg0, D_800A2078[arg1 * 3]);
    return temp;
}
