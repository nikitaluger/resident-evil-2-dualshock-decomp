/* identical to func_801952D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 g_titleOtBase[];
extern s32 g_titlePrimData[];
extern u8 gDrawBufferId;
void addPrimitive(s32, s32);
void addTitleCommonPrimitives(void);

/**
 * Adds the title screen's common sprite primitives to the ordering table for the current draw buffer.
 */
void drawTitleScreenPrimitives(void) {
    s32 *otWork;
    s32 *primWork;

    otWork = g_titleOtBase;
    primWork = g_titlePrimData;
    addPrimitive(otWork[0] + 4, (s32)((char *)primWork[0] + ((gDrawBufferId * 0x14) + 0x740)));
    addPrimitive(otWork[0] + 4, (s32)((char *)primWork[0] + ((gDrawBufferId * 0xC) + 0x768)));
    addTitleCommonPrimitives();
}
