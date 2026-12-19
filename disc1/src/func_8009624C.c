extern s32 D_800C40AC[];
extern void func_80096278(void);
extern void func_800962E0(void);

void func_8009624C(void) {
    do { s32 *t = D_800C40AC; t[0] = (s32)func_800962E0; } while (0);
    D_800C40AC[1] = (s32)func_80096278;
    D_800C40AC[-1] = 0;
    D_800C40AC[2] = 0;
}
