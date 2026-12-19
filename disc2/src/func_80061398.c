/* identical to func_800613C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800A88C0[];
extern void (*D_800A890C[])(u8 *, s32);
extern u8 D_800D4B3B;
extern u8 *D_800D7600;

s32 func_80015614(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);

void func_80061398(u8 *arg0) {
    s32 temp_a0;
    s32 temp_lo;
    s32 var_v0;
    u16 temp_v1;
    u8 *temp_d;

    temp_d = D_800D7600;
    if (arg0[6] == 0) {
        *(s8 *)(arg0 + 0x151) = 0;
        temp_lo = (*(s16 *)(arg0 + 0x156) << 0xC) / *(s16 *)(arg0 + 0x162);
        if (D_800D4B3B & 1) {
            *(s8 *)(arg0 + 0x151) = 1;
        }
        if (temp_lo < 0x7D0) {
            *(s8 *)(arg0 + 0x151) = 1;
        }
        if (temp_lo < 0x320) {
            *(s8 *)(arg0 + 0x151) = 2;
        }
    }
    if (temp_d != NULL) {
        D_800A890C[D_800A88C0[temp_d[8]]](arg0, *(u16 *)(arg0 + 0x10E));
    }
    temp_a0 = func_80015614(arg0, *(s16 *)(arg0 + 0x218), *(s16 *)(arg0 + 0x21A), 0x400);
    temp_v1 = *(u16 *)(arg0 + 0x21E);
    if (temp_v1 >= 0xBB9U) {
        var_v0 = 0xC01;
        if (temp_a0 == 0) {
            var_v0 = 0x101;
        }
        *(s32 *)(arg0 + 4) = var_v0;
    } else if (temp_v1 >= 0x1771U) {
        var_v0 = 0xD01;
        if (temp_a0 == 0) {
            var_v0 = 0x201;
        }
        *(s32 *)(arg0 + 4) = var_v0;
    }
}
