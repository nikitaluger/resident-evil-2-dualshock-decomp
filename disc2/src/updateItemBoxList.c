/* identical to func_8006FC58 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 Id;
    u8 Num;
    u8 Size;
    u8 pad;
} ITEM_WORK;

typedef struct {
    u8 field0;
    u8 field1;
    u8 field2;
    u8 pad;
} ARR8880_WORK;

typedef struct {
    u8 pad0[0x211C];
    u16 Padd1;
    u8 pad211E[0x2128 - 0x211E];
    s32 Key_trg;
    u8 pad212C[0x84C4 - 0x212C];
    u8 Max_item_num;
    u8 pad84C5[0x8854 - 0x84C5];
    ITEM_WORK Item_work[10];
    u8 pad887C[4];
    ARR8880_WORK Arr8880[64];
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
    u8 pad17[0x24 - 0x17];
    u8 field_24;
    u8 field_25;
    u8 pad26[0x50 - 0x26];
    s16 field_50;
    s16 field_52;
} STATUS;

extern GLOBAL gGpuWork;
extern STATUS gStatusWork;
extern s32 gSysFlag;
extern s32 gKeyTrigger;
extern u8 gStatusExitFlag;
extern u8 gItemGetSequenceStep;
extern s8 D_800D5BCD;
extern u8 gItemUseFlags;

void soundEffect(s32 arg0, s32 arg1);
void drawItemName(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void setupItemIcon(u32 arg0, u32 arg1, s32 arg2);
void exchangeInventoryBoxItem(void);
void drawItemCursor(s32 arg0);

/**
 * Handles the item-box list submenu in the status screen: navigates the cursor, scrolls the visible
 * item list, confirms selections, and updates the displayed item icons and names.
 */
void updateItemBoxList(void) {
    STATUS *pSt;
    GLOBAL *pG;
    u32 c_old;
    s32 i;
    u32 temp;
    u32 tmp3;
    s32 tmp52;
    s32 tmp52b;
    s32 tmp52c;

    pSt = &gStatusWork;
    pG = &gGpuWork;

    switch (pSt->Sub_rtn1) {
    case 0: {
        u32 cur;

        cur = pSt->Icursol_main;
        c_old = (u8)cur;
        if (gSysFlag < 0) {
            if ((pG->Padd1 & 0x2000) != 0) {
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
                if ((u8)cur >= 2 && (u8)cur != 10) {
                    pSt->Icursol_main = cur - 2;
                } else {
                    pSt->Sub_rtn0--;
                    c_old = 10;
                }
            }
            if (c_old != pSt->Icursol_main) {
                soundEffect(0x04040000, 0);
            }
        }
        if ((pG->Key_trg & 0x1000) != 0) {
            soundEffect(0x04060000, 0);
            pSt->Sub_rtn1 = 1;
            goto fin;
        }
        if ((pG->Key_trg & 0x2000) != 0) {
            soundEffect(0x04050000, 0);
            pSt->Sub_rtn0 = 0;
            goto fin;
        }
        if (((gKeyTrigger & 0x4000) != 0) && (gStatusExitFlag == 1)) {
            soundEffect(0x04050000, 0);
            gItemGetSequenceStep = 1;
        }
        break;
    }
    case 1: {
        if (gSysFlag < 0) {
            if ((pG->Padd1 & 0x1000) != 0) {
                soundEffect(0x02140000, 0);
                pSt->Sub_rtn1 = 2;
                temp = pG->Arr8880[(pSt->field_24 - 1) & 0x3F].field0;
                setupItemIcon(7, temp, temp * 0x4B0 + 0x8019C000);
                goto fin;
            }
            if ((pG->Padd1 & 0x4000) != 0) {
                soundEffect(0x02140000, 0);
                pSt->Sub_rtn1 = 3;
                temp = pG->Arr8880[(pSt->field_24 + 5) & 0x3F].field0;
                setupItemIcon(7, temp, temp * 0x4B0 + 0x8019C000);
                goto fin;
            }
            if ((pG->Padd1 & 0x4) != 0) {
                s32 tmp24_a1;
                soundEffect(0x04060000, 0);
                tmp24_a1 = pSt->field_24 - 5;
                pSt->field_24 = tmp24_a1 & 0x3F; goto draw5;
            }
            if ((pG->Padd1 & 0x8) != 0) {
                s32 tmp24_a2;
                soundEffect(0x04060000, 0);
                tmp24_a2 = pSt->field_24 + 5;
                pSt->field_24 = tmp24_a2 & 0x3F; goto draw5;
            }
        }
        if ((pG->Key_trg & 0x2000) != 0) {
            soundEffect(0x04050000, 0);
            pSt->Sub_rtn1 = 0;
            goto fin;
        }
        if ((pG->Key_trg & 0x1000) != 0) {
            soundEffect(0x04060000, 0);
            pSt->Sub_rtn1 = 4;
            goto fin;
        }
        break;
    }
    case 2: {
        u32 t;

        pSt->Exit_flg = 0;
        t = pSt->Sub_rtn2;
        pSt->Sub_rtn2 = t + 1;
        if ((u8)t >= 6) {
            s32 tmp24_a3;
            if ((pG->Padd1 & 0x1000) == 0) {
                pSt->Sub_rtn1 = 1;
            } else {
                soundEffect(0x02140000, 0);
            }
            pSt->field_25 = 0;
            pSt->Sub_rtn2 = 0;
            tmp24_a3 = pSt->field_24 - 1;
        pSt->field_24 = tmp24_a3 & 0x3F;
draw5:
            temp = pG->Arr8880[(pSt->field_24 - 1) & 0x3F].field0;
            setupItemIcon(7, temp, temp * 0x4B0 + 0x8019C000);
            for (i = 0; i < 5; i++) {
                temp = pG->Arr8880[(pSt->field_24 + i) & 0x3F].field0;
                setupItemIcon(i * 3 + 10, temp, temp * 0x4B0 + 0x8019C000);
            }
        } else {
            pSt->field_25 += 3;
        }
        if ((pG->Arr8880[(pSt->field_24 - 1) & 0x3F].field0) != 0) {
            tmp52 = D_800D5BCD + 9;
            drawItemName(pSt->field_50 + 7, pSt->field_52 + tmp52, 6, pG->Arr8880[(pSt->field_24 - 1) & 0x3F].field0);
        } else {
            tmp52b = D_800D5BCD + 9;
            drawItemName(pSt->field_50 + 7, pSt->field_52 + tmp52b, 6, 100);
        }
        break;
    }
    case 3: {
        u32 t;

        pSt->Exit_flg = 0;
        t = pSt->Sub_rtn2;
        pSt->Sub_rtn2 = t + 1;
        if ((u8)t >= 6) {
            if ((pG->Padd1 & 0x4000) == 0) {
                pSt->Sub_rtn1 = 1;
            } else {
                soundEffect(0x02140000, 0);
            }
            pSt->field_25 = 0;
            pSt->Sub_rtn2 = 0;
            pSt->field_24 = (pSt->field_24 + 1) & 0x3F;
            temp = pG->Arr8880[(pSt->field_24 + 5) & 0x3F].field0;
            setupItemIcon(7, temp, temp * 0x4B0 + 0x8019C000);
            for (i = 0; i < 5; i++) {
                temp = pG->Arr8880[(pSt->field_24 + i) & 0x3F].field0;
                setupItemIcon(i * 3 + 10, temp, temp * 0x4B0 + 0x8019C000);
            }
        } else {
            pSt->field_25 -= 3;
        }
        tmp3 = pG->Arr8880[(pSt->field_24 + 5) & 0x3F].field0;
        if (tmp3 == 0) {
            tmp3 = 100;
        }
        tmp52c = D_800D5BCD + 0x81;
        drawItemName(pSt->field_50 + 7, pSt->field_52 + tmp52c, 6, tmp3);
        break;
    }
    case 4: {
        pSt->Exit_flg = 0;
        pSt->Sub_rtn1 = 0;
        exchangeInventoryBoxItem();
        break;
    }
    case 5: {
        pSt->Exit_flg = 0;
        if ((gItemUseFlags & 0x80) == 0) {
            pSt->Sub_rtn1 = 1;
        }
        goto end;
    }
    default:
        break;
    }
fin:
    drawItemName(0x10, 0xAF, 6, pG->Item_work[pSt->Icursol_main].Id);
end:
    drawItemCursor(pG->Item_work[pSt->Icursol_main].Size);
}
