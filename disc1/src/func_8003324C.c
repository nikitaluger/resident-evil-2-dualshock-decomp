extern u16 gVmDisp[];
extern s32 D_800D5268;
extern s32 D_800D7678;
extern u16 D_800D7626;
extern u16 D_800D762A;
extern u16 D_800D762C;
extern u16 D_800D762E;
extern u16 D_800D7630;
extern s8 D_800D7684;

void func_80088E64(void);
void LoadImage(u16 *arg0, s32 arg1);
void func_80094A58(s32 arg0, u16 arg1);

void func_8003324C(void) {
    u16 temp_v0;
    u16 *p;

    p = gVmDisp;
    if (D_800D5268 != 0) {
        func_80088E64();
        D_800D5268 = 0;
    }
    p[0] = D_800D7626;
    LoadImage(p, D_800D7678);
    temp_v0 = D_800D762E + 1;
    D_800D762E = temp_v0;
    if (temp_v0 < D_800D7630) {
        D_800D7626 += D_800D762A;
        func_80094A58(D_800D7678, D_800D762C);
        return;
    }
    D_800D7684 = 1;
}
