extern void (*D_800C39A0)(s32);
extern s32 D_800C39D0;
extern s32 D_800C39D4;
extern s32 D_800C39EC;
extern s32 D_800C39F0;
extern s32 D_800C40B8[];
extern s32 D_800C40BC[];

s32 func_80096134(s32 arg0) {
    s32 temp_s1;
    s32 *p;

    temp_s1 = (D_800C39F0 * 2) | (D_800C39EC == 0);
    if (temp_s1 != arg0) {
        D_800C39D4 = 0;
        if (arg0 & 1) {
            s32 *p_a1;
            D_800C39EC = 0;
            p_a1 = D_800C40B8;
            if (*p_a1 >= 0x96) {
                D_800C39A0(D_800C39D0);
            }
            *p_a1 = 0;
        } else {
            D_800C39EC = 1;
        }
        if (arg0 & 2) {
            D_800C39F0 = 1;
            p = D_800C40BC;
            if (*p >= 0x96) {
                D_800C39A0(D_800C39D0 + 0xF0);
            }
            *p = 0;
        } else {
            D_800C39F0 = 0;
        }
        D_800C39D4 = 1;
    }
    do { return temp_s1; } while (0);
}
