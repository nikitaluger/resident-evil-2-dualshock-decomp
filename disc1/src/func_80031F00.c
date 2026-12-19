extern s32 D_800A20B8[];
extern s32 D_800A20BC[];
extern s32 *D_800A20C0[];
extern char D_80010AD8[];

s32 CdRead(s32, s32, s32, char *);
void func_8003208C(s32);

void func_80031F00(s32 arg0) {
    CdRead(D_800A20B8[arg0 * 3], *D_800A20C0[arg0 * 3], 0, D_80010AD8);
    func_8003208C(D_800A20BC[arg0 * 3]);
}
