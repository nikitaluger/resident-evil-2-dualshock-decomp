/* identical to func_80078AC0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *D_800AB1D8;
extern s32 D_800AB228;
extern void (*volatile D_800AB210)(void);
void func_80079144(void);
void func_8009568C(u32 arg0, s32 arg1);

void func_80078A78(void) {
    u32 var_v1;

    if (D_800AB228 == 0) {
        func_80079144();
    }
    *(volatile u16 *)((u8 *)D_800AB1D8 + 0x1AA) &= 0xFFCF;
    var_v1 = 0;
    if ((*(volatile u16 *)((u8 *)D_800AB1D8 + 0x1AA) & 0x30) != 0) {
        while (1) {
            var_v1++;
            if (var_v1 >= 0xF01) {
                break;
            }
            if ((*(volatile u16 *)((u8 *)D_800AB1D8 + 0x1AA) & 0x30) == 0) {
                var_v1--;
                break;
            }
        }
    }
    if (D_800AB210 != NULL) {
        D_800AB210();
    } else {
        func_8009568C(0xF0000009, 0x20);
    }
}
