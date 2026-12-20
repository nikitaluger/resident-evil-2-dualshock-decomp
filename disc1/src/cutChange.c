/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 getRoomCut();                                /* extern */
extern s32 pCcutNext;
extern s8 gNextCutNo;

void cutChange(s8 arg0) {
    gNextCutNo = arg0;
    pCcutNext = getRoomCut();
}
