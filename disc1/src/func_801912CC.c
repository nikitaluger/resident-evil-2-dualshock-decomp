extern s32 gSystemFlg[];
extern s32 dieDemo;
void closeBgmAndVabs(s32 *);
void func_80031FE4(void);
void func_801912CC(void) {
    s32 *p;
    s32 m1;
    s32 m2;
    s32 v;
    m1 = 0xFFEFFFFF;
    m2 = 0xBFFFFFFF;
    p = gSystemFlg;
    *(s16 *)((u8 *)&dieDemo + 0x1B6) = 0;
    v = *p & ~0x100;
    v &= m1;
    v &= m2;
    *p = v;
    closeBgmAndVabs(p);
    func_80031FE4();
}
