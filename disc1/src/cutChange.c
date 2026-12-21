/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 getRoomCut();                                /* extern */
extern s32 pCcutNext;
extern s8 gNextCutNo;

/**
 * Requests a cut change: stores the pending cut number and resolves it against the current room's cut
 * table, saving the matching entry in pCcutNext.
 */
void cutChange(s8 cutNo) {
    gNextCutNo = cutNo;
    pCcutNext = getRoomCut();
}
