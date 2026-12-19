/* identical to func_8002A9C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad0[0x14C];
    u8 field14C;
    u8 field14D;
    u8 pad14E[0x178 - 0x14E];
    s32 field178;
} S_arg0;

s32 func_8002A9C8(S_arg0 *arg0, s32 arg1) {
    s32 ret;
    s32 temp_v1;
    u32 temp_a2;
    u8 temp_v0;

    temp_v1 = arg1 + (arg0->field14C * 4);
    temp_a2 = *(u32 *) temp_v1;
    temp_v1 = arg1 + (temp_a2 >> 0x10) + (arg0->field14D * 4);
    arg0->field178 = temp_v1;
    temp_v0 = arg0->field14D + 1;
    temp_a2 &= 0xFFFF;
    arg0->field14D = temp_v0;
    if ((u32) (temp_v0 & 0xFF) < temp_a2) {
        ret = 0;
    } else {
        arg0->field14D = 0;
        ret = 1;
    }
    return ret;
}
