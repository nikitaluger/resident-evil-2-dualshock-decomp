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

extern GLOBAL gGame;
extern STATUS gStatus;
extern s32 gKeyTrigger;
extern u8 gStatusExitFlg;
extern u8 gStatusSubRoutine;
void stageSoundEffect(s32, s32);

/**
 * Handles input on the item status screen: moves the main cursor up/down with the pad and plays a
 * cursor sound when it moves, then on confirm or cancel clears the sub-routine chain (or steps back
 * out of it) and plays the matching sound effect.
 */
void itemStatusCursorUpdate(void) {
    STATUS *pSt;
    GLOBAL *pG;
    u32 c_old;

    pSt = &gStatus;
    pG = &gGame;

    c_old = pSt->Mcursol0;
    pSt->Exit_flg = 1;
    if ((s32) pG->System_flg < 0) {
        if (((pG->Padd1 & 0x2000) != 0) && (pSt->Mcursol0 < 3)) {
            pSt->Mcursol0++;
        }
        if (((pG->Padd1 & 0x8000) != 0) && (pSt->Mcursol0 != 0)) {
            pSt->Mcursol0--;
        }
        if (c_old != pSt->Mcursol0) {
            stageSoundEffect(0x04040000, 0);
        }
    }
    if ((pG->Key_trg & 0x1000) != 0) {
        switch (pSt->Mcursol0) {
        case 0:
        case 1:
        case 2:
            pSt->Sub_rtn0 = 5 - pSt->Mcursol0;
            pSt->Sub_rtn1 = 0;
            pSt->Sub_rtn2 = 0;
            pSt->Sub_rtn3 = 0;
            pSt->Sub_rtn4 = 0;
            pSt->Sub_rtn5 = 0;
            pSt->Sub_rtn6 = 0;
            pSt->Icursol_main = 0;
            stageSoundEffect(0x04060000, 0);
            break;
        case 3:
            pSt->Sub_rtn0 = 0;
            stageSoundEffect(0x04050000, 0);
            break;
        }
    }
    if ((pG->Key_trg & 0x2000) != 0) {
        stageSoundEffect(0x04050000, 0);
        pSt->Sub_rtn0 = 0;
    }
    if (((gKeyTrigger & 0x4000) != 0) && (gStatusExitFlg == 1)) {
        stageSoundEffect(0x04050000, 0);
        gStatusSubRoutine = 0;
    }
}
