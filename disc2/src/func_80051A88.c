extern s32 gSystemFlags;
extern s8 gAotCallbackState[];
extern void *gAotCallback;
extern s8 D_800D4667;
extern s32 gSavedSystemFlags;
extern void *gCurSceAot;
extern void aotItemUseCallback(void);
typedef struct {
    char pad0[0xC];
    u16 mC;
} Rec_func_80051AB0_D_800EAD94;
s32 func_80051A88(void) {
    gte_decl_u16_a0(t);
    {
        gte_decl_ptr_v1(Rec_func_80051AB0_D_800EAD94, p);
        p = (Rec_func_80051AB0_D_800EAD94 *) gCurSceAot;
        do { gAotCallback = &aotItemUseCallback; } while (0);
        gSavedSystemFlags = gSystemFlags;
        gAotCallbackState[0] = 0;
        t = p->mC;
    }
    {
        gte_decl_oldv_v1(m);
        m = 0xFF000000;
        gSystemFlags |= m;
    }
    D_800D4667 = (s8) t;
    return 0;
}
