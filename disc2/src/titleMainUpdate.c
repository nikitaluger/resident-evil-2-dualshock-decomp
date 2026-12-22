/* identical to Title_main_select in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void cdReadSectors(s32 arg0, void *arg1, s32 arg2, void *arg3);
void fadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void fadeAdjust(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fadeGetStatus(s32 arg0);
void taskSleep(s32 arg0);
void soundEffect(s32 arg0, s32 arg1);
void drawTitleMenu(void);
void titleMainMenuTask(void);
void titleModeSelectTask(void);
void titleGameModeTask(void);
void titleSoundMenuTask(void);
void drawTitleScreenPrimitives(void);
void updateTitleBackground(void);
extern u16 pad1Trigger;
extern s32 gSysFlag[];
extern u8 D_800CFB3F;
extern char D_800DF348[];
extern u16 gTitleTimer;
extern u16 g_titleFadeLevel[];
extern u16 g_titleFadeStep;
extern u8 gTitleRoutineIndex;
extern u8 g_titleFadeState;
extern u8 g_titleState;
extern u8 D_8019701E;
extern u16 D_80197054;
extern u16 D_80197056;
extern u16 D_80197058;
extern u8 jtbl_8019005C[];

/**
 * Per-frame update for the main title screen: advances the logo fade animation, counts elapsed frames,
 * handles controller input, dispatches to the title sub-mode tasks and starts the attract-mode demo
 * playback when it times out.
 */
void titleMainUpdate(void) {
    s32 value;
    u16 *fadeAnglePtr;
    s32 *flagsPtr;

    fadeAnglePtr = g_titleFadeLevel;
    *fadeAnglePtr += g_titleFadeStep;
    fadeSet(0x200, 0, 7, 1);
    fadeAdjust(0, *(s16 *)fadeAnglePtr, 0, 0);
    if (fadeGetStatus(0) != 0) {
        g_titleFadeStep = 0;
        value = -1;
        *fadeAnglePtr = value;
    }
    gTitleTimer += 1;
    if (gTitleTimer >= 0x708) {
        if (gTitleTimer == 0x708) {
            value = 0x100;
            g_titleFadeStep = value;
            *fadeAnglePtr = 0;
        } else {
            if (fadeGetStatus(0) != 0) {
                fadeSet(0x200, 0, 7, 1);
                fadeAdjust(0, 0x7FFF, 0, 0);
                flagsPtr = gSysFlag;
                *flagsPtr |= 0x2000;
                cdReadSectors(D_800CFB3F + 0x1D7, D_800DF348, 0, jtbl_8019005C);
                D_800CFB3F++;
                if (2 < D_800CFB3F) {
                    D_800CFB3F = 0;
                }
                gTitleRoutineIndex = 3;
            }
        }
        if ((pad1Trigger & 0x9FF) != 0) {
            soundEffect(0x4050000, 0);
            gTitleTimer = 0;
            value = -0x1000;
            g_titleFadeStep = value;
            g_titleState = 0;
        }
    } else {
        if (pad1Trigger != 0) {
            D_80197058 = 0x80;
            D_80197054 = 0x80;
            D_80197056 = 0;
            gTitleTimer = 0;
        }
        switch (g_titleFadeState) {
        case 0:
            titleMainMenuTask();
            break;
        case 1:
            titleModeSelectTask();
            break;
        case 2:
            titleSoundMenuTask();
            break;
        case 4:
            titleGameModeTask();
            break;
        case 3:
            gTitleRoutineIndex = D_8019701E + 2;
            if (gTitleRoutineIndex != 5) {
                soundEffect(0x4000000, 0);
                fadeSet(0x100, -0x800, 7, 1);
                while (fadeGetStatus(0) == 0) {
                    drawTitleMenu();
                    updateTitleBackground();
                    taskSleep(1);
                }
                fadeSet(0x200, 0x80, 7, 1);
                fadeAdjust(0, 0x200, 0x101010, 0);
                while (fadeGetStatus(0) == 0) {
                    drawTitleMenu();
                    updateTitleBackground();
                    taskSleep(1);
                }
            } else {
                soundEffect(0x4060000, 0);
                fadeSet(0x200, 0x1800, 7, 1);
                fadeAdjust(0, 0x200, 0x101010, 0);
                while (1) {
                    if (fadeGetStatus(0) != 0) {
                        break;
                    }
                    updateTitleBackground();
                    drawTitleMenu();
                    taskSleep(1);
                }
            }
            fadeSet(0x200, 0, 7, 1);
            fadeAdjust(0, 0x7FFF, 0xFFFFFF, 0);
            taskSleep(1);
            break;
        }
    }
    drawTitleScreenPrimitives();
}
