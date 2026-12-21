extern s32 gBackFunc;
extern u8 gBackFuncRtn;
s32 mojiSetMessage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 findItemSlotById(s32 arg0);
extern u8 gGame[];
extern s32 gSystemFlg;
extern s32 gStopFlags;
extern s8 gDoorDemoFlg;
extern s32 gStopFlagsBak;
extern u8 gMessageFlags;

/**
 * Frame callback for the save-point (typewriter) entrance, installed in gBackFunc.
 * In routine 0 it checks for an ink ribbon (item 0x1E) and opens the save prompt,
 * or restores the stop flags and closes the entrance when there is none. In
 * routine 1 it waits for the message to finish, then either restores the stop
 * flags (prompt cancelled) or flags the save/door transition, and clears the
 * message work fields.
 */
void saveEntrance(void) {
    u8 *pGame;
    s32 routine;

    pGame = gGame;
    routine = gBackFuncRtn;
    switch (routine) {
    case 0:
        if (findItemSlotById(0x1E) >= 0) {
            mojiSetMessage(0, 0x100, 1, 0xFF000000);
            gBackFuncRtn = 1;
            return;
        }
        gStopFlags = gStopFlagsBak;
        mojiSetMessage(0, 0x100, 0, 0xFF000000);
        gBackFunc = 0;
        gBackFuncRtn = 0;
        return;
    case 1:
        if ((gMessageFlags & 0x80) == 0) {
            if ((gMessageFlags & 1) == 0) {
                gDoorDemoFlg = 1;
                gSystemFlg |= 0x40000;
            } else {
                gStopFlags = gStopFlagsBak;
            }
            /* clear the pending message word and its state byte */
            *(s32 *)(pGame + 0x82B4) = 0;
            *(u8 *)(pGame + 0x8062) = 0;
        }
        break;
    }
}
