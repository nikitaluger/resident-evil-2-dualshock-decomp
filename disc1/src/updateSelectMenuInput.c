void stageSoundEffect(s32 arg0, s32 arg1);
void applySelectMenuSelection(void);
void stepSelectMenuAnimation(void);

extern u8 gSelectMenuFlags;
extern s32 gKeyTrigger;
extern s32 gPadTrigger;
extern u16 gPadHeld;
extern s32 gSelectMenuState;
extern u8 checkMemoryCardFormat[];

/**
 * Select-menu input handler for one frame: when the entry animation is idle it handles confirm
 * (Triangle/R1), previous (Square) and next (Circle), updating the selected entry, rebuilding the
 * entry models and playing the menu sound. It then advances the menu animation; confirm sets the
 * animation target and returns early.
 */
void updateSelectMenuInput(void) {
    u8 *menuBase;
    s8 sel;

    menuBase = (u8 *)checkMemoryCardFormat + 0x40;
    if (gSelectMenuFlags & 1) {
        goto tail;
    }
    if ((gKeyTrigger & 0x1000) || (gPadTrigger & 0x800)) {
        *menuBase = 3;
        stageSoundEffect(0x04060000, 0);
        return;
    }
    if (gPadHeld & 0x8000) {
        if (((gSelectMenuState & 0x020000FF) == 0x02000001) || ((gSelectMenuState & 0x040000FF) == 0x04000000)) {
            goto tail;
        }
        sel = *(u8 *)&gSelectMenuState - 1;
        *(u8 *)&gSelectMenuState = sel;
        if (sel < 0) {
            *(u8 *)&gSelectMenuState = 3;
        }
        applySelectMenuSelection();
        stageSoundEffect(0x04040000, 0);
    }
    if ((gPadHeld & 0x2000) && ((*(s32 *)(menuBase + 0x784) & 0x040000FF) != 0x04000002)) {
        sel = *(u8 *)(menuBase + 0x784) + 1;
        *(u8 *)(menuBase + 0x784) = sel;
        if (sel >= 4) {
            *(u8 *)(menuBase + 0x784) = 0;
        }
        applySelectMenuSelection();
        stageSoundEffect(0x04040000, 0);
    }
tail:
    stepSelectMenuAnimation();
}
