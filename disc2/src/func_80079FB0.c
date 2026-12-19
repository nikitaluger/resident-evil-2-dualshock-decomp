/* identical to func_80079FF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8007A140(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
s16 func_800845A0(s16 arg0, u16 *arg1, u16 *arg2);
extern char D_800EA208[];

void func_80079FB0(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
    u16 sp10;
    u16 sp12;
    s16 var_s2;

    var_s2 = arg2;
    func_800845A0((s16)(arg0 | (arg1 << 8)), &sp10, &sp12);
    if (sp10 < arg2) {
        var_s2 = sp10;
    } else if (sp12 < arg2) {
        var_s2 = sp12;
    }
    func_8007A140(arg0, arg1, var_s2, arg3);
    *(s32 *)(*(u8 **)((char *)D_800EA208 + arg0 * 4) + arg1 * 0xB0 + 0x98) |= 0x20;
    *(s32 *)(*(u8 **)((char *)D_800EA208 + arg0 * 4) + arg1 * 0xB0 + 0x98) &= ~0x10;
}
