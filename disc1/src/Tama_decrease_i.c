s32 Check_event_flg(s32 arg0, u32 arg1);
void func_800694B8(u32 no, u32 num);
extern u8 D_800D46CC[];
extern u8 D_800D4A3D[];
extern u8 D_800D5BF8;
extern u8 D_800D5C18;
extern u16 D_800D5C1C[];

s32 Tama_decrease_i(u32 arg0, s32 arg1)
{
    u32 temp_s2;
    u32 var_s0;

    temp_s2 = D_800D5BF8;
    var_s0 = *(D_800D4A3D + (temp_s2 * 4));
    if (Check_event_flg((s32)&D_800D46CC, arg0) != 0) {
        return 1;
    }
    if (var_s0 == 0xFF) {
        return 1;
    }
    if ((arg0 == 0xF) || (arg0 == 0x12)) {
        (*(u16 *)((u8 *)&D_800D5C18 + 4))++;
        if ((s16)(*(u16 *)((u8 *)&D_800D5C18 + 4)) < 8) {
            return 1;
        }
        *(u16 *)((u8 *)&D_800D5C18 + 4) = 0;
        if (var_s0 == 0) {
            return 0;
        }
        var_s0--;
        func_800694B8(temp_s2, var_s0);
    }
    if (arg0 == 0x10) {
        u16 *p = D_800D5C1C;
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
