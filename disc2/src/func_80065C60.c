/* identical to func_80065C88 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8004A7E0(void *arg0, s32 *arg1, s32 arg2, s32 arg3);
void func_80016200(void *arg0, s32 arg1, s32 arg2);
extern void (*D_800A8D4C[])(void *, s32, s32);

void func_80065C60(void *arg0, s32 arg1, s32 arg2) {
    s32 sp10[3];
    s32 var_s1;
    s32 var_s2;
    u16 temp_v0;
    u16 temp_v1;
    u16 temp_v1_2;

    var_s1 = arg1;
    var_s2 = arg2;
    if (*(u8 *)((u8 *)arg0 + 8) < 0x10U) {
        temp_v1 = *(u16 *)((u8 *)arg0 + 0x10E);
        if (!(temp_v1 & 0x4000)) {
            *(u16 *)((u8 *)arg0 + 0x10E) = temp_v1 | 0x5000;
        }
        if (!(*(u16 *)((u8 *)arg0 + 0x10E) & 0x1000)) {
            sp10[0] = *(s16 *)((u8 *)arg0 + 0x1D8);
            sp10[2] = *(s16 *)((u8 *)arg0 + 0x1DA);
            sp10[1] = 0;
            func_8004A7E0(arg0, sp10, 0, 0);
        }
    }
    if ((u32)(*(u8 *)((u8 *)arg0 + 8) - 0x10) < 0x10U) {
        var_s1 = *(s32 *)((u8 *)arg0 + 0x108);
        var_s2 = *(s32 *)((u8 *)arg0 + 0x17C);
    }
    temp_v1_2 = *(u16 *)((u8 *)arg0 + 0x1CC);
    if (!(temp_v1_2 & 0x10)) {
        D_800A8D4C[*(u8 *)((u8 *)arg0 + 5)](arg0, var_s1, var_s2);
    } else if (!(temp_v1_2 & 0x20)) {
        D_800A8D4C[*(u8 *)((u8 *)arg0 + 5)](arg0, var_s1, var_s2);
    }
    temp_v0 = *(u16 *)((u8 *)arg0 + 0x1CC) ^ 0x20;
    *(u16 *)((u8 *)arg0 + 0x1CC) = temp_v0;
    if (temp_v0 & 1) {
        func_80016200(arg0, 0, 0);
    }
    if (*(u16 *)((u8 *)arg0 + 0x1CC) & 2) {
        func_80016200(arg0, 0, 1);
    }
}
