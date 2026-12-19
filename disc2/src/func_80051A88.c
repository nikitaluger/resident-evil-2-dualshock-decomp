extern s32 D_800CFB94;
extern s8 D_800D4202[];
extern void *D_800D4454;
extern s8 D_800D4667;
extern s32 D_800DF344;
extern void *D_800EAD4C;
extern void func_80051ADC(void);
typedef struct {
    char pad0[0xC];
    u16 mC;
} Rec_func_80051AB0_D_800EAD94;
s32 func_80051A88(void) {
    gte_decl_u16_a0(t);
    {
        gte_decl_ptr_v1(Rec_func_80051AB0_D_800EAD94, p);
        p = (Rec_func_80051AB0_D_800EAD94 *) D_800EAD4C;
        do { D_800D4454 = &func_80051ADC; } while (0);
        D_800DF344 = D_800CFB94;
        D_800D4202[0] = 0;
        t = p->mC;
    }
    {
        gte_decl_oldv_v1(m);
        m = 0xFF000000;
        D_800CFB94 |= m;
    }
    D_800D4667 = (s8) t;
    return 0;
}
