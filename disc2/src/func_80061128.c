/* identical to func_80061150 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
extern u8 D_800A88C0[];
extern void (*D_800A8900[])(u8 *, s32);
extern u8 D_800CFBB5[];
extern s32 D_800CFBE8;
extern s32 D_800CFBF0;
extern u8 D_800D4B3B;
extern u8 *D_800D7600;

s32 func_80015614(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);
s32 func_80015930(void *arg0, void *arg1);

void func_80061128(u8 *arg0) {
    s32 temp_a0;
    s32 temp_lo;
    s32 var_v0;
    u16 temp_v1;
    u8 *temp_d;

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
    temp_d = D_800D7600;
    if ((temp_d != NULL) && (D_800CFBAE[0] & 1)) {
        D_800A8900[D_800A88C0[temp_d[8]]](arg0, *(u16 *)(arg0 + 0x10E));
    }
    temp_a0 = func_80015614(arg0, *(s16 *)(arg0 + 0x218), *(s16 *)(arg0 + 0x21A), 0x400);
    if (*(u16 *)(arg0 + 0x21C) & 0x8000) {
        var_v0 = 0xC01;
        if (temp_a0 == 0) {
            var_v0 = 0x101;
        }
        *(s32 *)(arg0 + 4) = var_v0;
    } else if (((*(u16 *)(arg0 + 0x10E) & 0xF) == 0xA) && (*(u16 *)(arg0 + 0x21E) >= 0x1F5U)) {
        var_v0 = 0xC01;
        if (temp_a0 == 0) {
            var_v0 = 0x101;
        }
        *(s32 *)(arg0 + 4) = var_v0;
    } else {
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
        } else if (((u32) *(u32 *)(arg0 + 0x1F0) < 0xFA0U) && (D_800CFBB5[0] == 2) && (func_80015930(arg0, &D_800CFBB5[-5]) == 0) && (func_80015614(arg0, D_800CFBE8, D_800CFBF0, 0x200) == 0)) {
            var_v0 = 0x301;
            *(s32 *)(arg0 + 4) = var_v0;
        } else if (((u32) *(u32 *)(arg0 + 0x1F0) < 0x3E8U) && (D_800CFBB5[0] == 1) && (func_80015930(arg0, &D_800CFBB5[-5]) == 0) && (func_80015614(arg0, D_800CFBE8, D_800CFBF0, 0x200) == 0)) {
            var_v0 = 0x301;
            *(s32 *)(arg0 + 4) = var_v0;
        }
    }
}
