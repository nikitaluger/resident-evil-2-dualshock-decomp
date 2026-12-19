/* identical to func_8007F358 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D780C;
void func_8007F430(s32 *arg0, s32 arg1);
void func_80083648(s32 arg0);
extern char D_800CBC8A[];
extern char D_800CBC8E[];
extern char D_800CBC98[];
extern char D_800CBC9A[];
extern char D_800CBC9C[];
extern char D_800CBC9E[];
extern s16 D_800DCC02;
extern u8 D_800D780C;

void func_8007F310(s32 arg0) {
    struct {
        s32 sp10;
        s32 sp14;
        s16 sp18;
        s16 sp1A;
        char pad0[8];
        s16 sp24;
        char pad1[6];
        s32 sp2C;
        char pad2[0x1A];
        u16 sp4A;
        s16 sp4C;
    } sp;
    s16 var_s0;
    s32 temp_v0_2;

    sp.sp14 = 0x60093;
    var_s0 = 0;
    sp.sp24 = 0x1000;
    sp.sp2C = 0x1000;
    sp.sp4A = 0x80FF;
    sp.sp18 = 0;
    sp.sp1A = 0;
    sp.sp4C = 0x4000;
    if (D_800D780C != 0) {
        do {
            temp_v0_2 = var_s0 * 0x36;
            *(s16 *)(D_800CBC8A + temp_v0_2) = 0x18;
            *(s16 *)(D_800CBC8E + temp_v0_2) = 0;
            *(s16 *)(D_800CBC98 + temp_v0_2) = 0xFF;
            *(s16 *)(D_800CBC9A + temp_v0_2) = 0;
            *(s16 *)(D_800CBC9C + temp_v0_2) = 0;
            *(s16 *)(D_800CBC9E + temp_v0_2) = 0xFF;
            sp.sp10 = 1 << var_s0;
            func_8007F430(&sp.sp10, var_s0);
            D_800DCC02 = var_s0;
            func_80083648(1);
            var_s0++;
        } while (var_s0 < (s32)D_800D780C);
    }
}
