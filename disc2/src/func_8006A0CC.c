s32 func_80077318(s32 arg0, u32 arg1);
void func_800694B8(u32 no, u32 num);
extern u8 D_800D4684[];
extern u8 D_800D49F5[];
extern u8 D_800D5BB0;
extern u8 D_800D5BD0;
extern u16 D_800D5BD4[];

s32 func_8006A0CC(u32 arg0, s32 arg1)
{
    u32 temp_s2;
    u32 var_s0;

    temp_s2 = D_800D5BB0;
    var_s0 = *(D_800D49F5 + (temp_s2 * 4));
    if (func_80077318((s32)&D_800D4684, arg0) != 0) {
        return 1;
    }
    if (var_s0 == 0xFF) {
        return 1;
    }
    if ((arg0 == 0xF) || (arg0 == 0x12)) {
        (*(u16 *)((u8 *)&D_800D5BD0 + 4))++;
        if ((s16)(*(u16 *)((u8 *)&D_800D5BD0 + 4)) < 8) {
            return 1;
        }
        *(u16 *)((u8 *)&D_800D5BD0 + 4) = 0;
        if (var_s0 == 0) {
            return 0;
        }
        var_s0--;
        func_800694B8(temp_s2, var_s0);
    }
    if (arg0 == 0x10) {
        u16 *p = D_800D5BD4;
        u16 v = *p + 1;
        *p = v;
        if ((s16)v < 8) {
            return 1;
        }
        *p = 0;
        if (var_s0 == 0) {
            return 0;
        }
        var_s0--;
        func_800694B8(temp_s2, var_s0);
    }
    if (arg0 == 0xE) {
        if (arg1 != 0) {
            var_s0 -= 2;
        } else {
            var_s0--;
        }
        func_800694B8(temp_s2, var_s0);
        return 1;
    }
    if (var_s0 != 0) {
        func_800694B8(temp_s2, var_s0 - 1);
        return 1;
    }
    return 0;
}
