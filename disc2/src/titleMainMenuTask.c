/* identical to func_801924C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 padTrigger;
extern u16 gItemGetSequenceActive;
extern s32 gKeyTrigger;
extern s32 gSysFlag;
extern u8 g_titleState;
extern u8 gTitleAnimCounter;
extern u8 gTitleAnimStep;
extern u8 D_80197022;
typedef struct { u8 pad0[2]; u8 m2; u8 m3; u8 pad4[2]; u8 m6; u8 m7; u8 pad8[5]; u8 mD; } TitleStruct;
extern TitleStruct titleWork;
void padVibSet0(s32 arg0, s32 arg1);
void padVibSet1(s32 arg0, s32 arg1, s32 arg2);
void padVibFadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void soundEffect(u32 arg0, void *arg1);
void drawTitleMainMenuRows(u8 arg0, u8 arg1, s32 arg2, s32 arg3);
void updateTitleAnimCounter(void);
/**
 * Per-frame update of the main title menu: initializes the menu state on first entry, moves the
 * highlighted row up/down with the d-pad (with a sound cue), and on confirm or cancel switches to the
 * selected mode or starts its transition effects. Row 0 opens the mode-select submenu; rows 1-2 play a
 * sound and change the next screen mode.
 */
void titleMainMenuTask(void) {
    TitleStruct *work;
    s32 selectedRow;
    s32 nextMode;

    work = &titleWork;
    if (g_titleState != 0) {
        if (g_titleState != 1) {
            return;
        }
        goto main_block;
    }
    gTitleAnimStep = 2;
    D_80197022 = 0;
    gTitleAnimCounter = 0;
    g_titleState = 1;
main_block:
    if (gSysFlag < 0) {
        if ((gItemGetSequenceActive & 0x4000) && (work->m7 < 3)) {
            work->m7++;
            soundEffect(0x04040000, NULL);
        }
        if ((gItemGetSequenceActive & 0x1000) && (work->m7 != 0)) {
            work->m7--;
            soundEffect(0x04040000, NULL);
        }
    }
    updateTitleAnimCounter();
    drawTitleMainMenuRows(work->m7, 0, 0, 0);
    if ((gKeyTrigger & 0x1000) || (padTrigger & 0x800)) {
        selectedRow = work->m7;
        switch (selectedRow) {
        case 0:
            work->m6 = 0;
            work->m2 = 3;
            work->m3 = 0;
            padVibSet0(7, 0);
            padVibSet1(9, 0xFF, 0);
            padVibFadeSet(4, 0xFF, 0x3C, 0xA);
            return;
        case 1:
            soundEffect(0x04060000, NULL);
            nextMode = 1;
            goto shared;
        case 2:
            soundEffect(0x04060000, NULL);
            work->m6 = 2;
            nextMode = 4;
shared:
            work->m7 = 0;
            work->m2 = (u8)nextMode;
            work->m3 = 0;
            work->mD = 0;
            break;
        case 3:
            work->m6 = 3;
            work->m2 = 3;
            work->m3 = 0;
            break;
        }
    }
}
