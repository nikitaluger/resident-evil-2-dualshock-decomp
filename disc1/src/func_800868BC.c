extern volatile s32 *D_800ACD08;
extern s32 D_800ACD0C;
extern void func_800860B4(s32, void *);
extern void func_80086B38(s32 *, s32);
extern void func_80086A90(void);
extern void func_8008690C(void);

void *func_800868BC(void) {
    func_80086B38(&D_800ACD0C, 8);
    *D_800ACD08 = 0;
    func_800860B4(3, func_8008690C);
    return func_80086A90;
}
