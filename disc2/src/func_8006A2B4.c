/* identical to func_8006A2B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char D_800A9DD8[];
extern char D_800A9DDC[];
extern char D_800D49F4[];
extern char D_800D49F5[];
extern u8 D_800D5BB0;
s32 func_800696CC(s32 arg0);
void func_80069714(void);
void func_800694B8(s32 arg0, s32 arg1);

void func_8006A2B4(void) {
    s32 temp;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_a0;
    u8 temp_a1;
    s32 var_s0;

    temp_v0 = *(D_800D49F4 + (D_800D5BB0 * 4)) * 8;
    temp_v0 = temp_v0;
    var_s0 = *(D_800A9DD8 + temp_v0);
    temp = *(u8 *)(*(s32 *)(D_800A9DDC + temp_v0));
    temp = func_800696CC(temp) * 4;
    temp_v1 = temp;
    temp_a1 = *(D_800D49F5 + temp_v1);
    temp_a0 = temp_a1 & 0xFF;
    if ((u32) var_s0 < (u32) temp_a0) {
        *(D_800D49F5 + temp_v1) = temp_a1 - var_s0;
    } else {
        *(D_800D49F4 + temp_v1) = 0;
        var_s0 = temp_a0;
        func_80069714();
    }
    func_800694B8(D_800D5BB0, *(D_800D49F5 + (D_800D5BB0 * 4)) + var_s0);
}
