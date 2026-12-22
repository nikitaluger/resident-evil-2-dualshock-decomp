/* identical to func_8006A994 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 Id;
    u8 Num;
    u8 Size;
    u8 pad;
} ITEM_WORK;

typedef struct {
    u8 pad0[0x211C];
    u16 Padd1;
    u8 pad211E[0x2128 - 0x211E];
    s32 Key_trg;
    u8 pad212C[0x398C - 0x212C];
    s32 System_flg;
    u8 pad3990[0x84C4 - 0x3990];
    u8 Max_item_num;
    u8 pad84C5[0x8854 - 0x84C5];
    ITEM_WORK Item_work[10];
} GLOBAL;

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
    u8 pad9;
    u8 Equip_item_id;
    u8 padB;
    u8 Icursol_main;
    u8 field_D;
    u8 Mcursol0;
    u8 Mcursol1;
    u8 pad10[0x16 - 0x10];
    u8 Exit_flg;
    u8 pad17[0x48 - 0x17];
    u16 field_48;
} STATUS;

extern GLOBAL gGpuWork;
extern STATUS gStatusWork;
extern s32 gSysFlag;
extern s32 gKeyTrigger;
extern u8 gStatusExitFlag;
extern u8 gItemGetSequenceStep;
extern u8 g_fileExtraRow;
extern u8 gCommonFlags;

void soundEffect(s32 arg0, s32 arg1);
void drawItemName(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void buildFileScreenRows(s32 arg0, s32 arg1);
void drawItemListSlots(s32 arg0);
void drawItemCursor(s32 arg0);
void setBitFlag(void *arg0, s32 arg1);
void clearBitFlag(void *arg0, s32 arg1);
s32 checkBitFlag(void *arg0, s32 arg1);
void handleItemMenuState(void);
void inventoryExamineFile(void);
void useSelectedInventoryItem(void);

/**
 * Updates the inventory status screen state machine, handling item-list navigation, the action
 * submenu, and dispatching item actions while redrawing the UI.
 */
void updateStatusScreen(void) {
    STATUS *pSt;
    GLOBAL *pG;
    u32 c_old;

    pSt = &gStatusWork;
    pG = &gGpuWork;

    switch (pSt->Sub_rtn1) {
    case 0: {
        u32 cur;
        c_old = pSt->Icursol_main;
        pSt->Exit_flg = 1;
        if (gSysFlag < 0) {
            if ((pG->Padd1 & 0x2000) != 0) {
                cur = pSt->Icursol_main;
                if ((u8)cur < pG->Max_item_num - 1) {
                    if (pG->Item_work[(u8)cur].Size == 1) {
                        pSt->Icursol_main = cur + 1;
                    }
                    pSt->Icursol_main++;
                }
            }
            if ((pG->Padd1 & 0x8000) != 0) {
                u32 cur;
                cur = pSt->Icursol_main;
                if (((u8)cur != 0) && ((u8)cur != 10)) {
                    if (pG->Item_work[(u8)cur].Size == 2) {
                        if ((u8)cur == 1) {
                            pSt->Icursol_main = cur + 1;
                        } else {
                            pSt->Icursol_main = cur - 1;
                        }
                    }
                    pSt->Icursol_main--;
                }
            }
            if ((pG->Padd1 & 0x4000) != 0) {
                cur = pSt->Icursol_main;
                if ((u8)cur < pG->Max_item_num - 2) {
                    pSt->Icursol_main = cur + 2;
                } else if ((u8)cur == 10) {
                    pSt->Icursol_main = 1;
                }
            }
            if ((pG->Padd1 & 0x1000) != 0) {
                cur = pSt->Icursol_main;
                if ((u8)cur == 10) {
                    pSt->Sub_rtn0 = 2;
                    soundEffect(0x04050000, 0);
                    goto fin;
                } else if ((u8)cur < 2) {
                    pSt->Icursol_main = 10;
                } else {
                    pSt->Icursol_main = cur - 2;
                }
            }
            if (c_old != pSt->Icursol_main) {
                soundEffect(0x04040000, 0);
            }
        }
        if ((pG->Key_trg & 0x1000) != 0) {
            if (pG->Item_work[pSt->Icursol_main].Id != 0) {
                g_fileExtraRow = 0;
                if (pG->Item_work[pSt->Icursol_main].Id < 0x14) {
                    if (pG->Item_work[pSt->Icursol_main].Id == 4) {
u32 __repair_branch_cur_0;

                        __repair_branch_cur_0 = checkBitFlag(&gCommonFlags, 0x7E);
                        __repair_branch_cur_0 = (__repair_branch_cur_0 != 0);
                        buildFileScreenRows((__repair_branch_cur_0 << 1) | 1, 1);
                        g_fileExtraRow = 1;
                    } else {
                        buildFileScreenRows(1, 0);
                    }
                } else {
                    buildFileScreenRows(0, 0);
                }
                soundEffect(0x04060000, 0);
                pSt->Sub_rtn1 = 3;
                pSt->Sub_rtn2 = 0;
                pSt->field_48 += 0x41;
                goto fin;
            }
        }
        if ((pG->Key_trg & 0x2000) != 0) {
            soundEffect(0x04050000, 0);
            pSt->Sub_rtn0 = 2;
            goto fin;
        }
        if (((gKeyTrigger & 0x4000) != 0) && (gStatusExitFlag == 1)) {
            soundEffect(0x04050000, 0);
            gItemGetSequenceStep = 0;
        }
    fin:
        drawItemName(0x10, 0xAF, 2, pG->Item_work[pSt->Icursol_main].Id);
        break;
    }
    case 1: {
        pSt->Exit_flg = 1;
        if (gSysFlag < 0) {
            if (g_fileExtraRow != 0) {
                if ((pG->Padd1 & 0x4000) != 0) {
                    if (pSt->Mcursol1 != 0) {
                        pSt->Mcursol1--;
                    } else {
                        pSt->Mcursol1 = 3;
                    }
                }
                if ((pG->Padd1 & 0x1000) != 0) {
                    if (pSt->Mcursol1 == 3) {
                        pSt->Mcursol1 = 0;
                    } else {
                        pSt->Mcursol1++;
                    }
                }
            } else {
                if ((pG->Padd1 & 0x4000) != 0) {
                    if (pSt->Mcursol1 == 1) {
                        pSt->Mcursol1 = 3;
                    } else {
                        pSt->Mcursol1--;
                    }
                }
                if ((pG->Padd1 & 0x1000) != 0) {
                    if (pSt->Mcursol1 == 3) {
                        pSt->Mcursol1 = 1;
                    } else {
                        pSt->Mcursol1++;
                    }
                }
            }
            if ((pG->Padd1 & 0x5000) != 0) {
                soundEffect(0x04040000, 0);
            }
        }
        if ((pG->Key_trg & 0x1000) != 0) {
            pSt->Sub_rtn1 = 2;
            pSt->Sub_rtn3 = 0;
            pSt->Sub_rtn2 = pSt->Mcursol1;
            pSt->field_D = pSt->Icursol_main;
            soundEffect(0x04060000, 0);
        } else if ((pG->Key_trg & 0x2000) != 0) {
            pSt->Sub_rtn1 = 4;
            pSt->Sub_rtn2 = 0;
            soundEffect(0x04050000, 0);
        }
        drawItemListSlots(g_fileExtraRow);
        break;
    }
    case 2: {
        drawItemListSlots(g_fileExtraRow);
        switch (pSt->Sub_rtn2) {
        case 0: {
            u8 *p;
            s32 t;
            p = &gCommonFlags;
            if (checkBitFlag(p, 0x7E) != 0) {
                clearBitFlag(p, 0x7E);
                t = 0;
            } else {
                setBitFlag(p, 0x7E);
                t = 2;
            }
            buildFileScreenRows(t | 1, 1);
            pSt->Mcursol1 = 0;
            pSt->Sub_rtn1 = 1;
            pSt->Sub_rtn2 = 0;
            break;
        }
        case 1:
            handleItemMenuState();
            break;
        case 2:
            inventoryExamineFile();
            break;
        case 3:
            useSelectedInventoryItem();
            break;
        }
        break;
    }
    case 3: {
        u32 t;
        t = pSt->Sub_rtn2;
        pSt->Sub_rtn2 = t + 1;
        if (t >= 4) {
            pSt->Sub_rtn1 = 1;
            pSt->Sub_rtn2 = 0;
        }
        pSt->field_48 -= 0xD;
        drawItemListSlots(g_fileExtraRow);
        }
        break;
    case 4: {
        u32 t;
        t = pSt->Sub_rtn2;
        pSt->Sub_rtn2 = t + 1;
        if (t >= 4) {
            pSt->Sub_rtn1 = 0;
            pSt->Sub_rtn2 = 0;
        }
        pSt->field_48 += 0xD;
        drawItemListSlots(g_fileExtraRow);
        }
        break;
    }
    drawItemCursor(pG->Item_work[pSt->Icursol_main].Size);
}
