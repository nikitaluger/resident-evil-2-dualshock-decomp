/* identical to func_80031F00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800A2074[];
extern s32 D_800A2078[];
extern s32 *D_800A207C[];
extern char D_80010AD8[];

s32 cdReadSectors(s32, s32, s32, char *);
void func_800320A8(s32);

void func_80031F1C(s32 arg0) {
    cdReadSectors(D_800A2074[arg0 * 3], *D_800A207C[arg0 * 3], 0, D_80010AD8);
    func_800320A8(D_800A2078[arg0 * 3]);
}
