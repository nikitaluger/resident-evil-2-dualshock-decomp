void cutChange(void);
extern u16 gCutNo[];
extern s8 gPrevCutNo;
extern s8 gBgChangeFlag;

/**
 * Requests a cutscene/background change: saves the current cut number, installs the new one, raises
 * the background-change flag and lets cutChange apply the pending cut. The previous cut number is kept
 * sign-extended for the cut module.
 */
void changeCut(u16 cutNo) {
    u16 oldCutNo;

    oldCutNo = gCutNo[0];
    gCutNo[0] = cutNo;
    gBgChangeFlag = 1;
    gPrevCutNo = (s8) oldCutNo;
    cutChange();
}
