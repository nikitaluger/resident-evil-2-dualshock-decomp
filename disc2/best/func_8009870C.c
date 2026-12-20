extern s32 D_800CBBE4;
extern s32 D_800E8948;

void func_8009870C(s32 arg0) {
    volatile u16 *p = (volatile u16 *)0x1F801120;
    u16 v = *p;
    D_800E8948 = arg0;
    D_800CBBE4 = v;
}
