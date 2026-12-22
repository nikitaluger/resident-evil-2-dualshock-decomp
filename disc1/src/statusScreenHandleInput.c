extern u16 gPadHeld;
extern s32 gKeyTrigger;
extern u8 gStatusSubRoutine[];
extern s8 gInvSlotCur;
void stageSoundEffect();

/**
 * Status/inventory screen input handler: while Cross is held it sets the gInvSlotCur flag, advances the
 * status subroutine counter and plays the confirm sound; Triangle or Circle cancels instead, resetting
 * the subroutine and playing the cancel sound.
 */
void statusScreenHandleInput(void) {
    if ((gPadHeld & 0x4000) != 0) {
        u8 *pSubRoutine;

        pSubRoutine = &gStatusSubRoutine[0];
        gInvSlotCur = 1;
        (*pSubRoutine)++;
        stageSoundEffect(0x04040000, 0);
    } else {
        if ((gKeyTrigger & 0x3000) != 0) {
            stageSoundEffect(0x04060000, 0);
            gStatusSubRoutine[0] = 0;
        }
    }
}
