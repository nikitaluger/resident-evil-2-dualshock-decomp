s32 func_80096570(s32 arg0);
void func_80096784(s32 arg0);

extern void (*D_800C399C)(s32);
extern s32 D_800C39D0;
extern s32 D_800C39D4;
extern s32 D_800C39DC;
extern s32 D_800C39E0;
extern s32 D_800C39E4;
extern s32 D_800C39EC;
extern s32 D_800C39F0;
extern void *D_800C3A00;
extern s32 D_800C3A04;
extern s32 D_800C40B8[];
extern s32 D_800C40BC[];

s32 func_800962E0(void) {
    D_800C3A04 = 1;
    if (D_800C39EC != 0) {
        if (D_800C40B8[0] < 0x96) {
            D_800C40B8[0] += 1;
        }
    }
    if (D_800C39F0 == 0) {
        if (D_800C40BC[0] < 0x96) {
            D_800C40BC[0] += 1;
        }
    }
    if (D_800C39D4 != 0) {
        if (D_800C39EC <= D_800C39F0) {
            D_800C39E0 = 0;
            D_800C39DC = D_800C39EC;
            if (func_80096570(D_800C39D0 + (D_800C39EC * 0xF0)) == 0) {
                D_800C399C(0xFFFF);
            }
            D_800C39E4 = 0;
            while (D_800C39F0 >= D_800C39DC) {
                func_80096784(D_800C39D0 + (D_800C39DC * 0xF0));
            }
            *(s16 *)((u8 *)D_800C3A00 + 0xE) = 0x88;
        }
    }
    return 0;
}
