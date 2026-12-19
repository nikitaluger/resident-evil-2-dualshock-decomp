/* identical to func_800810CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800D4C08[];
extern s16 D_800D4C10;
extern s16 D_800D4C12;
s32 func_800806BC(s32 *arg0);

void func_80081084(s16 arg0, s16 arg1) {
    s32 temp_v1;
    s32 temp_a2;

    temp_v1 = arg0 * 0x7FFF;
    temp_a2 = arg1 * 0x7FFF;
    D_800D4C08[0] = 6;
    D_800D4C10 = temp_v1 / 127;
    D_800D4C12 = temp_a2 / 127;
    func_800806BC(D_800D4C08);
}
