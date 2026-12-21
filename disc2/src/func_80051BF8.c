/* identical to func_80051C20 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 gAotWorkIndex;
extern s8 gAotCallbackState;
extern s8 D_800D5BBC;
extern void *gAotCallback;
extern void updateSceAotMove(void);
typedef struct {
    char pad[0xC];
    unsigned short mC;
    unsigned short mE;
} REC;
extern REC *gCurSceAot;
s32 func_80051BF8(void) {
    REC *p;
    u16 *pe;
    u16 t;
    p = gCurSceAot;
    gAotWorkIndex = (s8) p->mC;
    pe = (u16 *)((s8 *)p + 0xE);
    t = *pe;
    gAotCallback = (void *) updateSceAotMove;
    gAotCallbackState = 0;
    D_800D5BBC = t;
    return 0;
}
