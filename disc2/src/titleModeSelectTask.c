/* identical to func_801926E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern D80197000_t titleWork;
extern s32 padTrigger;
extern u16 gItemGetSequenceActive;
extern u16 pad1Trigger;
extern s32 gKeyTrigger[];
extern s32 gSysFlag;
extern s32 D_80196FA8;
extern s32 D_80196FAC;

extern void padVibSet0(s32, s32);
extern void padVibSet1(s32, s32, s32);
extern void padVibFadeSet(s32, s32, s32, s32);
extern void soundEffect(s32, s32);
extern void drawTitleMainMenuRows(s32, s32, s32, s32);
extern void drawTitleSubMenuRows(u8);
extern void updateTitleAnimCounter(void);

/**
 * Handles the title-screen mode-selection submenu, processing input, fade transitions, and confirming
 * or canceling the selected option.
 */
void titleModeSelectTask(void) {
    D80197000_t *p = &titleWork;
    s32 temp_a0;
    u8 temp_a0_2;
    u8 temp_v0;

    switch (p->unk3) {
    case 0:
        p->unkB = 0x80;
        p->unk9 = 2;
        p->unkA = 0;
        p->unkC = 0;
        p->unk8 = 0;
        D_80196FA8 = 0;
        p->unk3 = 1;
        D_80196FAC = (s32)p->unkE;
        /* fallthrough */
    case 1:
        temp_a0_2 = p->unkA + 1;
        p->unkA = temp_a0_2;
        p->unkB = (u8)(p->unkB - 0x10);
        p->unkC = (u8)(p->unkC + 0x10);
        if ((temp_a0_2 & 0xFF) == 8) {
            p->unkB = 0;
            p->unkC = 0x80;
            p->unk3 = (u8)(p->unk3 + 1);
        }
        break;
    case 2:
        if (gSysFlag < 0) {
            if ((gItemGetSequenceActive & 0x4000) && (p->unk7 == 0)) {
                p->unk7 += 1;
                soundEffect(0x04040000, 0);
            }
            if (gItemGetSequenceActive & 0x1000) {
                if (p->unk7 != 0) {
                    p->unk7 = (u8)(p->unk7 - 1);
                    soundEffect(0x04040000, 0);
                    goto block_17;
                }
                goto block_18;
            }
            goto block_17;
        }
block_17:
        if (p->unk7 == 0) {
block_18:
            if ((pad1Trigger & 0x8000) && (p->unkE == 1)) {
                p->unkE = 0;
                soundEffect(0x04040000, 0);
            }
            if ((pad1Trigger & 0x2000) && (p->unkE == 0)) {
                p->unkE = 1;
                soundEffect(0x04040000, 0);
            }
        }
        updateTitleAnimCounter();
        if (gKeyTrigger[0] & 0x2000) {
            soundEffect(0x04050000, 0);
            p->unk3 = 3;
            p->unkE = (u8)D_80196FAC;
        }
        if ((gKeyTrigger[0] & 0x1000) || (padTrigger & 0x800)) {
            if (p->unk7 == 0) goto do_select;
            if (p->unk7 == 1) goto do_cancel;
            goto after_confirm;
        do_select:
            temp_a0 = gSysFlag | 0x20000;
            gSysFlag = temp_a0;
            if (p->unkE == 1) {
                gSysFlag = temp_a0 | 0x20;
            }
            p->unk6 = 1;
            p->unk2 = 3;
            padVibSet0(7, 0);
            padVibSet1(9, 0xFF, 0);
            padVibFadeSet(4, 0xFF, 0x3C, 0xA);
            goto after_confirm;
        do_cancel:
            soundEffect(0x04050000, 0);
            p->unk3 = 3;
            p->unkE = 0;
        after_confirm:;
        }
        break;
    case 3:
        p->unk8 = 0;
        temp_v0 = p->unkA - 1;
        D_80196FA8 = 1;
        p->unkA = temp_v0;
        p->unkB += 0x10;
        p->unkC -= 0x10;
        if (!(temp_v0 & 0xFF)) {
            p->unkB = 0x80;
            p->unkC = 0;
            p->unk7 = 1;
            p->unk2 = 0;
            p->unk3 = 0;
            p->unk4 = 0;
        }
        break;
    }

    drawTitleSubMenuRows(p->unk7);
    drawTitleMainMenuRows(1, 1, 0x14, D_80196FA8);
}
