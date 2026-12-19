/* identical to func_80089E58 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s32 D_800C3D40[];
extern s8 D_800C3D44;
extern s32 D_800C3E34[];
extern u8 D_800C3E38[];
extern void (*D_800DCC60)(s32 arg0, u8 *arg1);
void func_8008BD40(u8 *arg0);
void func_8008A038(s32 arg0, s32 arg1, u8 *arg2);
void func_80089A9C(void);
void func_8008B010(u8 arg0, s32 arg1);
s32 func_8008B0C4(s32 arg0);

void func_80089E10(u8 arg0, u8 *arg1) {
    register s32 *idx_ptr;
    u8 *base;
    u8 *entry;
    s32 *p;
    s32 temp_a1;
    s32 temp_a2;
    s32 var_v1;
    s32 temp_v0;
    register s32 *count_ptr;
    s32 *temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_4;

    idx_ptr = D_800C3E34;
    base = (u8 *)idx_ptr - 0xC4;
    entry = base + *idx_ptr * 0x18;
    if (*(s32 *)entry != 0) {
        p = D_800C3D40;
        *p = *(s32 *)entry;
        D_800C3D44 = arg0;
        func_8008BD40((u8 *)p + 5);
        switch (arg0 & 0xFF) {
        case 2:
            temp_a1 = *idx_ptr + 1;
            temp_a2 = temp_a1 < 8;
            var_v1 = temp_a1;
            if (temp_a2 == 0) {
                var_v1 = 0;
            }
            if (*(s32 *)(base + var_v1 * 0x18) != *(s32 *)entry) {
                func_8008A038(*(s32 *)entry, 2, arg1);
                if (*(void (**)(s32, u8 *))(entry + 0x10) != NULL) {
                    (*(void (**)(s32, u8 *))(entry + 0x10))(2, arg1);
                }
                func_80089A9C();
            } else {
                *idx_ptr = temp_a1;
                if (temp_a2 == 0) {
                    *idx_ptr = 0;
                }
            }
            break;
        case 5:
            temp_v1_3 = *(s32 *)(entry + 0x14);
            if ((temp_v1_3 > 0) || (temp_v1_3 == -1)) {
                s32 neg1 = -1;
                *idx_ptr = idx_ptr[neg1];
                temp_v1_4 = *(s32 *)(entry + 0x14);
                if (temp_v1_4 != -1) {
                    *(s32 *)(entry + 0x14) = temp_v1_4 - 1;
                }
            } else {
                func_8008A038(*(s32 *)entry, 5, arg1);
                if (*(void (**)(s32, u8 *))(entry + 0x10) != NULL) {
                    (*(void (**)(s32, u8 *))(entry + 0x10))(5, arg1);
                }
                func_80089A9C();
            }
            break;
        }
    }
    if (D_800DCC60 != NULL) {
        D_800DCC60(arg0 & 0xFF, arg1);
    }
    temp_v0 = func_8008B0C4(0);
    if (temp_v0 == 1) {
        count_ptr = (s32 *)D_800C3E38;
        if ((*count_ptr > 0) && (func_8008B0C4(0) == temp_v0)) {
            temp_v1 = (s32 *)((u8 *)D_800C3E38 - 0xC8 + D_800C3E34[0] * 0x18);
            if (*temp_v1 != 0) {
                func_8008B010(*(u8 *)((u8 *)temp_v1 + 4), *(s32 *)((u8 *)temp_v1 + 0xC));
            }
        }
    }
}
