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

extern GLOBAL D_800CC1A0;
extern STATUS D_800D5BA8;
extern s32 D_800CE2C8;
extern u8 D_800D5BBE;
extern u8 D_800D5BA9;
void func_8005BA00(s32, s32);

void func_8006A7A8(void) {
    STATUS *pSt;
    GLOBAL *pG;
    u32 c_old;

    pSt = &D_800D5BA8;
    pG = &D_800CC1A0;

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
            func_8005BA00(0x04040000, 0);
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
            func_8005BA00(0x04060000, 0);
            break;
        case 3:
            pSt->Sub_rtn0 = 0;
            func_8005BA00(0x04050000, 0);
            break;
        }
    }
    if ((pG->Key_trg & 0x2000) != 0) {
        func_8005BA00(0x04050000, 0);
        pSt->Sub_rtn0 = 0;
    }
    if (((D_800CE2C8 & 0x4000) != 0) && (D_800D5BBE == 1)) {
        func_8005BA00(0x04050000, 0);
        D_800D5BA9 = 0;
    }
}
