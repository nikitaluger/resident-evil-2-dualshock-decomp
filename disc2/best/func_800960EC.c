/* Partial candidate from function #25769804519 in project #6; rechecked locally. */
extern void (*D_800C395C)(s32);
extern s32 D_800C398C;
extern s32 D_800C3990;
extern s32 D_800C39A8;
extern s32 D_800C39AC;
extern s32 D_800C4070[];
extern s32 D_800C4074[];

s32 func_800960EC(s32 arg0) {
    s32 temp_s1;
    s32 *p;

    temp_s1 = (D_800C39AC * 2) | (D_800C39A8 == 0);
    if (temp_s1 != arg0) {
        D_800C3990 = 0;
        if (arg0 & 1) {
            s32 *p_a1;
            D_800C39A8 = 0;
            p_a1 = D_800C4070;
            if (*p_a1 >= 0x96) {
                D_800C395C(D_800C398C);
            }
            *p_a1 = 0;
        } else {
            D_800C39A8 = 1;
        }
        if (arg0 & 2) {
            D_800C39AC = 1;
            p = D_800C4074;
            if (*p >= 0x96) {
                D_800C395C(D_800C398C + 0xF0);
            }
            *p = 0;
        } else {
            D_800C39AC = 0;
        }
        D_800C3990 = 1;
    }
    do { return temp_s1; } while (0);
}
