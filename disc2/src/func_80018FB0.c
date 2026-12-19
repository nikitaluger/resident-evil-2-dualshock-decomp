/* identical to func_80018FB0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800772C4(s32 arg0, u32 arg1);
extern s32 D_800CFB90;
extern s16 D_800D47D4[];

void func_80018FB0(void *arg0) {
    s16 *var_a0;

    if (D_800D47D4[0] >= 3) {
        var_a0 = &D_800D47D4[0] + 0x40;
        func_800772C4((s32) var_a0, *(u8 *) ((u8 *) arg0 + 0x1CE));
    } else if (D_800CFB90 & 0x02000000) {
        var_a0 = &D_800D47D4[0] + 0x40;
        func_800772C4((s32) var_a0, *(u8 *) ((u8 *) arg0 + 0x1CE));
    } else {
        var_a0 = &D_800D47D4[0] + 0x30;
        func_800772C4((s32) var_a0, *(u8 *) ((u8 *) arg0 + 0x1CE));
    }
}
