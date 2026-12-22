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
/**
 * Initializes the current SCE AOT move callback by loading work/index parameters from the active AOT
 * record and resetting callback state.
 */
s32 initAotMoveCallback(void) {
    REC *aot;
    u16 *paramPtr;
    u16 param;
    aot = gCurSceAot;
    gAotWorkIndex = (s8) aot->mC;
    paramPtr = (u16 *)((s8 *)aot + 0xE);
    param = *paramPtr;
    gAotCallback = (void *) updateSceAotMove;
    gAotCallbackState = 0;
    D_800D5BBC = param;
    return 0;
}
