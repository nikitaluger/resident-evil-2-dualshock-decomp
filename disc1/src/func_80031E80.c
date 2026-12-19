extern s32 D_800A20B8[];
extern s32 D_800A20BC[];
extern s32 *D_800A20C0[];
extern char D_80010AD0[];

s32 CdRead(s32, s32, s32, char *);
void func_80031F6C(s32, s32);

s32 func_80031E80(s32 arg0, s32 arg1) {
    s32 temp = CdRead(D_800A20B8[arg1 * 3], *D_800A20C0[arg1 * 3], 0, D_80010AD0);
    func_80031F6C(arg0, D_800A20BC[arg1 * 3]);
    return temp;
}
