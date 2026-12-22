/* identical to func_80192AC8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 padTrigger;
extern u16 gItemGetSequenceActive;
extern s32 gKeyTrigger[];
extern s32 gSysFlag;
extern s32 D_80196FB0;
extern u8 titleWork[];
extern s8 g_titleFadeState;
extern u8 g_titleState;
extern s8 D_8019701C;
extern u8 g_titleSelect;
extern s8 gTitleAnimCounter;
extern s8 gTitleAnimStep;
extern u8 D_80197022;
extern u8 g_titleLogoColorA;
extern u8 g_titleLogoColorB;

void padVibSet0(s32, s32);
void padVibSet1(s32, s32, s32);
void padVibFadeSet(s32, s32, s32, s32);
void soundEffect(s32, s32);
void drawTitleMainMenuRows(s32, s32, s32, s32);
void drawTitleGameModeRows(u8);
void updateTitleAnimCounter(void);

/**
 * Handles the title-screen game mode selection subtask, fading the menu in, processing left/right and
 * confirm/cancel input, then fading out to the next title state.
 */
void titleGameModeTask(void) {
    u8 *pWork = titleWork;
    u8 moveCount;
    u8 fadeCount;

    switch (g_titleState) {
    case 0:
        g_titleLogoColorA = 0x80;
        gTitleAnimStep = 2;
        D_80197022 = 0;
        g_titleLogoColorB = 0;
        gTitleAnimCounter = 0;
        D_80196FB0 = 0;
        g_titleState = 1;
        /* fallthrough */
    case 1:
        {
            u8 a = pWork[0xA];
            u8 b = pWork[0xB];
            u8 c = pWork[0xC];
            a++;
            b -= 0x10;
            c += 0x10;
            pWork[0xA] = a;
            moveCount = a;
            pWork[0xB] = b;
            pWork[0xC] = c;
            if ((moveCount & 0xFF) == 8) {
                pWork[0xB] = 0;
                pWork[0xC] = 0x80;
                pWork[3]++;
            }
        }
        break;
    case 2:
        if (gSysFlag < 0) {
            if ((gItemGetSequenceActive & 0x4000) && (g_titleSelect == 0)) {
                g_titleSelect++;
                soundEffect(0x04040000, 0);
            }
            if ((gItemGetSequenceActive & 0x1000) && (pWork[7] != 0)) {
                pWork[7]--;
                soundEffect(0x04040000, 0);
            }
        }
        updateTitleAnimCounter();
        if (gKeyTrigger[0] & 0x2000) {
            soundEffect(0x04050000, 0);
            pWork[3] = 3;
        }
        if ((gKeyTrigger[0] & 0x1000) || (padTrigger & 0x800)) {
            if (pWork[7] == 0) {
                s32 mask = 0x80020;
                *(s8 *)(pWork + 6) = 1;
                *(s8 *)(pWork + 2) = 3;
                gSysFlag = (gSysFlag | mask) | 0x20000;
                padVibSet0(7, 0);
                padVibSet1(9, 0xFF, 0);
                padVibFadeSet(4, 0xFF, 0x3C, 0xA);
            } else {
                soundEffect(0x04050000, 0);
                pWork[3] = 3;
            }
        }
        break;
    case 3:
        D_80196FB0 = 1;
        gTitleAnimCounter = 0;
        fadeCount = D_80197022 - 1;
        D_80197022 = fadeCount;
        g_titleLogoColorA += 0x10;
        g_titleLogoColorB -= 0x10;
        if (!(fadeCount & 0xFF)) {
            g_titleLogoColorA = 0x80;
            g_titleLogoColorB = 0;
            g_titleSelect = 2;
            g_titleFadeState = 0;
            g_titleState = 0;
            D_8019701C = 0;
        }
        break;
    }

    drawTitleGameModeRows(pWork[7]);
    drawTitleMainMenuRows(2, 2, 0x21, D_80196FB0);
}
