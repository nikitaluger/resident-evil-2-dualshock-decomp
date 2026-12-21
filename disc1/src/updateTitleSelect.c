typedef struct {
    s8 unk0;
    s8 pad1;
    s8 unk2;
    u8 unk3;
    s8 unk4;
    s8 pad5;
    s8 unk6;
    u8 unk7;
    s8 unk8;
    s8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 padD;
    u8 unkE;
} D80197000_t;

extern D80197000_t gTitleMainRoutine;
extern s32 gPadTrigger;
extern u16 gPadHeld;
extern u16 gKeyPressed;
extern s32 gKeyTrigger[];
extern s32 gSystemFlg;
extern s32 D_80196F90;
extern s32 D_80196F94;

extern void padVibSet0(s32, s32);
extern void padVibSet1(s32, s32, s32);
extern void padVibFadeSet(s32, s32, s32, s32);
extern void stageSoundEffect(s32, s32);
extern void drawTitleMainMenuRows(s32, s32, s32, s32);
extern void drawTitleSubMenuRows(u8);
extern void updateTitleMenuBlink(void);

/**
 * Per-frame update of the title-screen selection widget: it animates the highlight bar, toggles
 * between the two options on left/right input, handles confirm and cancel (including the Start
 * button), plays the menu sounds, and refreshes the drawn selection. A small state field drives the
 * opening, active and closing phases.
 */
void updateTitleSelect(void) {
    D80197000_t *pSel = &gTitleMainRoutine;
    s32 sysFlg;
    u8 animStep;
    u8 animStepDown;

    switch (pSel->unk3) {
    case 0:
        pSel->unkB = 0x80;
        pSel->unk9 = 2;
        pSel->unkA = 0;
        pSel->unkC = 0;
        pSel->unk8 = 0;
        D_80196F90 = 0;
        pSel->unk3 = 1;
        D_80196F94 = (s32)pSel->unkE;
        /* fallthrough */
    case 1:
        animStep = pSel->unkA + 1;
        pSel->unkA = animStep;
        pSel->unkB = (u8)(pSel->unkB - 0x10);
        pSel->unkC = (u8)(pSel->unkC + 0x10);
        if ((animStep & 0xFF) == 8) {
            pSel->unkB = 0;
            pSel->unkC = 0x80;
            pSel->unk3 = (u8)(pSel->unk3 + 1);
        }
        break;
    case 2:
        if (gSystemFlg < 0) {
            if ((gPadHeld & 0x4000) && (pSel->unk7 == 0)) {
                pSel->unk7 += 1;
                stageSoundEffect(0x04040000, 0);
            }
            if (gPadHeld & 0x1000) {
                if (pSel->unk7 != 0) {
                    pSel->unk7 = (u8)(pSel->unk7 - 1);
                    stageSoundEffect(0x04040000, 0);
                    goto block_17;
                }
                goto block_18;
            }
            goto block_17;
        }
block_17:
        if (pSel->unk7 == 0) {
block_18:
            if ((gKeyPressed & 0x8000) && (pSel->unkE == 1)) {
                pSel->unkE = 0;
                stageSoundEffect(0x04040000, 0);
            }
            if ((gKeyPressed & 0x2000) && (pSel->unkE == 0)) {
                pSel->unkE = 1;
                stageSoundEffect(0x04040000, 0);
            }
        }
        updateTitleMenuBlink();
        if (gKeyTrigger[0] & 0x2000) {
            stageSoundEffect(0x04050000, 0);
            pSel->unk3 = 3;
            pSel->unkE = (u8)D_80196F94;
        }
        if ((gKeyTrigger[0] & 0x1000) || (gPadTrigger & 0x800)) {
            if (pSel->unk7 == 0) goto do_select;
            if (pSel->unk7 == 1) goto do_cancel;
            goto after_confirm;
        do_select:
            sysFlg = gSystemFlg | 0x20000;
            gSystemFlg = sysFlg;
            if (pSel->unkE == 1) {
                gSystemFlg = sysFlg | 0x20;
            }
            pSel->unk6 = 1;
            pSel->unk2 = 3;
            padVibSet0(7, 0);
            padVibSet1(9, 0xFF, 0);
            padVibFadeSet(4, 0xFF, 0x3C, 0xA);
            goto after_confirm;
        do_cancel:
            stageSoundEffect(0x04050000, 0);
            pSel->unk3 = 3;
            pSel->unkE = 0;
        after_confirm:;
        }
        break;
    case 3:
        pSel->unk8 = 0;
        animStepDown = pSel->unkA - 1;
        D_80196F90 = 1;
        pSel->unkA = animStepDown;
        pSel->unkB += 0x10;
        pSel->unkC -= 0x10;
        if (!(animStepDown & 0xFF)) {
            pSel->unkB = 0x80;
            pSel->unkC = 0;
            pSel->unk7 = 1;
            pSel->unk2 = 0;
            pSel->unk3 = 0;
            pSel->unk4 = 0;
        }
        break;
    }

    drawTitleSubMenuRows(pSel->unk7);
    drawTitleMainMenuRows(1, 1, 0x14, D_80196F90);
}
