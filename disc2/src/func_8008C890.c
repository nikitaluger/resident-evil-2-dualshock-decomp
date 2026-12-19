/* identical to func_8008C8D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800AD2FC;
extern u8 D_800AD300[];
extern void func_8008CC44(s32);
extern void func_8008A338(s32, s32, s32, s32);

void func_8008C890(void) {
    s32 *p = D_800AD300;

    if (*p == 1) {
        func_8008CC44(D_800AD2FC);
        func_8008A338(9, 0, 0, -1);
    }
    *p = 0;
}
