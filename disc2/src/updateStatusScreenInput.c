/* identical to func_8006A7F0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 Main_rtn;
    u8 Sub_rtn0;
    u8 Sub_rtn1;
    u8 Sub_rtn2;
    u8 Sub_rtn3;
    u8 Sub_rtn4;
    u8 Sub_rtn5;
    u8 Sub_rtn6;
    u8 Equip_item_no;
    u8 pad9[3];
    u8 Icursol_main;
    u8 padD;
    u8 Mcursol0;
    u8 padF[0x16 - 0xF];
    u8 Exit_flg;
} STATUS;

typedef struct {
    u8 pad0[0x211C];
    u16 Padd1;
    u8 pad211E[0x2128 - 0x211E];
    s32 Key_trg;
    u8 pad212C[0x398C - 0x212C];
    s32 System_flg;
} GLOBAL;

extern GLOBAL gGpuWork;
extern STATUS g_statusScreenWork;
extern s32 keyTrigger;
extern u8 D_800D5BBE;
extern u8 gItemGetSequenceStep;
void soundEffect(s32, s32);

/**
 * Handles input on the status screen: while the screen is accepting input the D-pad moves the item
 * cursor up and down (with a sound when it moves); confirm opens the sub-screen for the selected entry
 * or backs out, and cancel closes the current sub-screen.
 */
void updateStatusScreenInput(void) {
    STATUS *pStatus;
    GLOBAL *pGame;
    u32 oldCursor;

    pStatus = &g_statusScreenWork;
    pGame = &gGpuWork;

    oldCursor = pStatus->Mcursol0;
    pStatus->Exit_flg = 1;
    if ((s32) pGame->System_flg < 0) {
        if (((pGame->Padd1 & 0x2000) != 0) && (pStatus->Mcursol0 < 3)) {
            pStatus->Mcursol0++;
        }
        if (((pGame->Padd1 & 0x8000) != 0) && (pStatus->Mcursol0 != 0)) {
            pStatus->Mcursol0--;
        }
        if (oldCursor != pStatus->Mcursol0) {
            soundEffect(0x04040000, 0);
        }
    }
    if ((pGame->Key_trg & 0x1000) != 0) {
        switch (pStatus->Mcursol0) {
        case 0:
        case 1:
        case 2:
            pStatus->Sub_rtn0 = 5 - pStatus->Mcursol0;
            pStatus->Sub_rtn1 = 0;
            pStatus->Sub_rtn2 = 0;
            pStatus->Sub_rtn3 = 0;
            pStatus->Sub_rtn4 = 0;
            pStatus->Sub_rtn5 = 0;
            pStatus->Sub_rtn6 = 0;
            pStatus->Icursol_main = 0;
            soundEffect(0x04060000, 0);
            break;
        case 3:
            pStatus->Sub_rtn0 = 0;
            soundEffect(0x04050000, 0);
            break;
        }
    }
    if ((pGame->Key_trg & 0x2000) != 0) {
        soundEffect(0x04050000, 0);
        pStatus->Sub_rtn0 = 0;
    }
    if (((keyTrigger & 0x4000) != 0) && (D_800D5BBE == 1)) {
        soundEffect(0x04050000, 0);
        gItemGetSequenceStep = 0;
    }
}
