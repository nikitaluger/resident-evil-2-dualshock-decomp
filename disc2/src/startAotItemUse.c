extern s32 gSysFlags;
extern s8 gAotCallbackState[];
extern void *gAotCallback;
extern s8 gAotItemId;
extern s32 gSavedSystemFlags;
extern void *gCurSceAot;
extern void aotItemUseCallback(void);
typedef struct {
    char pad0[0xC];
    u16 mC;
} Rec_func_80051AB0_D_800EAD94;
/**
 * Begins the AOT scene's item-use sequence: installs aotItemUseCallback as the scene callback, saves
 * the system flags, clears the callback state byte, reads the item id from the current AOT scene
 * record into gAotItemId, and ORs 0xFF000000 into the system flags. Always returns 0.
 */
s32 startAotItemUse(void) {
    gte_decl_u16_a0(t);
    {
        gte_decl_ptr_v1(Rec_func_80051AB0_D_800EAD94, p);
        p = (Rec_func_80051AB0_D_800EAD94 *) gCurSceAot;
        do { gAotCallback = &aotItemUseCallback; } while (0);
        gSavedSystemFlags = gSysFlags;
        gAotCallbackState[0] = 0;
        t = p->mC;
    }
    {
        gte_decl_oldv_v1(m);
        m = 0xFF000000;
        gSysFlags |= m;
    }
    gAotItemId = (s8) t;
    return 0;
}
