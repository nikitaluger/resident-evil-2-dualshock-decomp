extern s32 gStopFlags;
extern s8 gBackFuncRtn[];
extern void *gBackFunc;
extern s8 D_800D46AF;
extern s32 gStopFlagsBak;
extern void *D_800EAD94;
extern void saveEntrance(void);
typedef struct {
    char pad0[0xC];
    u16 mC;
} Rec_func_80051AB0_D_800EAD94;
s32 func_80051AB0(void) {
    gte_decl_u16_a0(t);
    {
        gte_decl_ptr_v1(Rec_func_80051AB0_D_800EAD94, p);
        p = (Rec_func_80051AB0_D_800EAD94 *) D_800EAD94;
        do { gBackFunc = &saveEntrance; } while (0);
        gStopFlagsBak = gStopFlags;
        gBackFuncRtn[0] = 0;
        t = p->mC;
    }
    {
        gte_decl_oldv_v1(m);
        m = 0xFF000000;
        gStopFlags |= m;
    }
    D_800D46AF = (s8) t;
    return 0;
}
