extern u8 gGame[];
extern u8 gStatus[];
extern u8 gStatusExitFlg;
extern s32 gSystemFlg;
extern u8 gMessageFlags;
extern u8 Item_info[];
extern u8 D_80011BA8[];

void stageSoundEffect(s32 arg0, s32 *arg1);
u32 checkItemMix(void);
void statusDrawItemCursor(u32 type);
void drawItemName(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u32 getEmptyItemSlot(u32 arg0);
void moveItemIcon(u32 base, u32 object);
void drawItemIcon(u32 set_no);
void setItemWork(u32 no, u32 id, u32 num, u32 size);
void setItemWorkNum(u32 no, u32 num);
void statusLoadItemIcon(u32 set_no, u32 *data_addr);
void mojiSetMessage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u32 CdRead(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);
void setItemMoveVector(u32 arg0);

/* Status item menu state machine: handles cursor movement, item mixing, icon moves, quantity splits, and slot swaps across the item box / carried inventory screens, driving CD reads and icon drawing as state advances. */ void handleItemMenuState(void) {
    u8 *pG;
    u8 *pSt;
    u16 id_m;
    u32 id_s;
    u32 total_num;
    s32 wtmp;

    pG = gGame;
    pSt = gStatus;
    {
        u8 *bc = pG + pSt[0xC] * 4;
        u8 *bs = pG + pSt[0xD] * 4;
        id_m = *(u8 *)(bc + 0x8854);
        id_s = *(u8 *)(bs + 0x8854);
        total_num = *(u8 *)(bc + 0x8855) + *(u8 *)(bs + 0x8855);
    }
    gStatusExitFlg = 0;
    switch (pSt[4]) {
    case 0: {
        u8 *pItem;
        u32 orig;
        u32 cur0;
        u32 cur;
        cur0 = pSt[0xD];
        orig = (u8) cur0;
        if (gSystemFlg < 0) {
            if ((*(u16 *)(pG + 0x211C) & 0x2000) != 0) {
                if ((s32) orig < *(u8 *)(pG + 0x84C4) - 1) {
                    pItem = pG + orig * 4;
                    if (*(u8 *)(pItem + 0x8856) == 1) {
                        pSt[0xD] = cur0 + 1;
                    }
                    pSt[0xD]++;
                }
            }
            if ((*(u16 *)(pG + 0x211C) & 0x8000) != 0) {
                cur = pSt[0xD];
                if (((u8) cur != 0) && ((u8) cur != 10)) {
                    pItem = pG + (u8) cur * 4;
                    if (*(u8 *)(pItem + 0x8856) == 2) {
                        if ((u8) cur == 1) {
                            pSt[0xD] = cur + 1;
                        } else {
                            pSt[0xD] = cur - 1;
                        }
                    }
                    pSt[0xD]--;
                }
            }
            if ((*(u16 *)(pG + 0x211C) & 0x4000) != 0) {
                u32 cur;
                cur = pSt[0xD];
                if ((u8) cur < *(u8 *)(pG + 0x84C4) - 2) {
                    pSt[0xD] = cur + 2;
                } else if ((u8) cur == 10) {
                    pSt[0xD] = 1;
                }
            }
            if ((*(u16 *)(pG + 0x211C) & 0x1000) != 0) {
                u32 cur;
                cur = pSt[0xD];
                if ((u8) cur != 10) {
                    if ((u8) cur < 2) {
                        pSt[0xD] = 10;
                    } else {
                        pSt[0xD] = cur - 2;
                    }
                }
            }
            if (orig != pSt[0xD]) {
                stageSoundEffect(0x04040000, (s32 *) 0);
            }
        }
        if ((*(s32 *)(pG + 0x2128) & 0x1000) != 0) {
            u32 res;
            res = checkItemMix();
            pSt[4] = res;
            if ((res & 0xFF) != 0) {
                stageSoundEffect(0x04060000, (s32 *) 0);
            } else {
                stageSoundEffect(0x04070000, (s32 *) 0);
            }
        } else if ((*(s32 *)(pG + 0x2128) & 0x2000) != 0) {
            stageSoundEffect(0x04050000, (s32 *) 0);
            pSt[2] = 1;
            pSt[3] = 0;
            pSt[4] = 0;
        }
        pItem = pG + pSt[0xD] * 4;
        statusDrawItemCursor(*(u8 *)(pItem + 0x8856));
        pItem = pG + pSt[0xD] * 4;
        drawItemName(0x10, 0xAF, 2, *(u8 *)(pItem + 0x8854));
        break;
    }
    case 1: {
        u8 *pItem;
        u32 t;
        t = pSt[5];
        pSt[5] = t + 1;
        if (t < 10) {
            pSt[0x1E] += pSt[0x1C];
            pSt[0x1F] += pSt[0x1D];
            pSt[0x22] += pSt[0x20];
            pSt[0x23] += pSt[0x21];
            pItem = pG + pSt[0xD] * 4;
            statusDrawItemCursor(*(u8 *)(pItem + 0x8856));
            break;
        }
        if (pSt[6] != 0) {
            pSt[0xC] = pSt[0xD];
        }
        pSt[0x23] = 0;
        pSt[0x22] = 0;
        pSt[0x1F] = 0;
        pSt[0x1E] = 0;
        pSt[0x21] = 0;
        pSt[0x20] = 0;
        pSt[0x1D] = 0;
        pSt[0x1C] = 0;
        pSt[5] = 0;
        pSt[6] = 0;
        pSt[4]++;
        break;
    }
    case 2: {
        u8 *pItem;
        u8 *pItem2;
        s32 no;
        s32 next;
        s32 calc;
        s32 half;
        pSt[5]++;
        if ((pSt[5] & 0xFF) < 4) {
            if (pSt[6] == 0) {
                break;
            }
        } else {
            no = getEmptyItemSlot(0);
            if ((u32) no < 9) {
                if (no < *(u8 *)(pG + 0x84C4) - (s32) getEmptyItemSlot(1)) {
                    next = no + 1;
                    half = next / 2;
                    half += 1;
                    calc = half + no;
                    moveItemIcon(calc, (no / 2) + no);
                    pItem = pG + no * 4;
                    pItem2 = pG + next * 4;
                    *(u8 *)(pItem + 0x8854) = *(u8 *)(pItem2 + 0x8854);
                    *(u8 *)(pItem + 0x8855) = *(u8 *)(pItem2 + 0x8855);
                    *(u8 *)(pItem + 0x8856) = *(u8 *)(pItem2 + 0x8856);
                    pSt[5] = 0;
                    if ((pSt[8] & 0xFF) == next) {
                        pSt[8]--;
                    }
                    drawItemIcon(calc);
                    setItemWork(next, 0, 0, 0);
                    if (pSt[6] == 0) {
                        break;
                    }
                }
            }
        }
        pSt[2] = 4;
        pSt[6] = 0;
        pSt[5] = 0;
        pSt[4] = 0;
        pSt[3] = 0;
        break;
    }
    case 3: {
        u32 t;
        t = pSt[5];
        pSt[5] = t + 1;
        if (t == 0) {
            mojiSetMessage(0xAF0010, 0xE400, 2, 0);
            break;
        }
        if ((gMessageFlags & 0x80) == 0) {
            pSt[5] = 0;
            pSt[4] = 0;
            pSt[3] = 0;
            pSt[2] = 0;
        }
        break;
    }
    case 4: {
        CdRead(0xAC, (u32 *) 0x801A0000, 0, D_80011BA8);
        statusLoadItemIcon((pSt[0xC] >> 1) + pSt[0xC], (u32 *) (0x801A0000 + pSt[0x27] * 1200));
        {
            u8 *pI;
            pI = pG + pSt[0xC] * 4;
            *(u8 *)(pI + 0x8854) = pSt[0x26];
        }
        {
            u8 *pI;
            pI = pG + pSt[0xC] * 4;
            *(u8 *)(pI + 0x8855) = Item_info[pSt[0x26] * 8];
        }
        if (pSt[0xC] == pSt[8]) {
            pSt[0xA] = pSt[0x26];
        }
        if (pSt[0xD] == pSt[8]) {
            pSt[8] = pSt[0xC];
            pSt[0xA] = pSt[0x26];
        }
        setItemWork(pSt[0xD], 0, 0, 0);
        drawItemIcon((pSt[0xD] >> 1) + pSt[0xD]);
        pSt[4] = 1;
        pSt[6] = 0;
        pSt[5] = 0;
        setItemMoveVector(0);
        break;
    }
    case 5: {
        {
            u8 *pI;
            pI = pG + pSt[0xC] * 4;
            if ((*(u8 *)(pI + 0x8855) == Item_info[id_m * 8]) && (*(u8 *)(pI + 0x8854) < 0x14)) {
                pSt[4] = 3;
                pSt[5] = 0;
                break;
            }
        }
        {
            u8 *pI;
            pI = pG + pSt[0xC] * 4;
            if (!((*(u8 *)(pI + 0x8854) == 0xF) && (*(u8 *)(pI + 0x8855) == 0xFF))) {
                wtmp = id_m * 8;
                if (Item_info[wtmp] >= total_num) {
                    setItemWorkNum(*(volatile u8 *)(pSt + 0xC), total_num);
                    setItemWork(pSt[0xD], 0, 0, 0);
                    drawItemIcon((pSt[0xD] >> 1) + pSt[0xD]);
                } else {
                    setItemWorkNum(*(volatile u8 *)(pSt + 0xC), Item_info[wtmp]);
                    {
                        u8 *pI2;
                        pI2 = pG + pSt[0xD] * 4;
                        *(u8 *)(pI2 + 0x8855) = total_num - Item_info[wtmp];
                    }
                }
                pSt[4] = 1;
                pSt[6] = 0;
                pSt[5] = 0;
                setItemMoveVector(0);
            } else {
                pSt[4] = 3;
                pSt[5] = 0;
            }
        }
        break;
    }
    case 6: {
        {
            u8 *pI;
            pI = pG + pSt[0xD] * 4;
            if ((*(u8 *)(pI + 0x8855) == Item_info[id_s * 8]) && (*(u8 *)(pI + 0x8854) < 0x14)) {
                pSt[4] = 3;
                pSt[5] = 0;
                break;
            }
        }
        {
            u8 *pI;
            pI = pG + pSt[0xD] * 4;
            if ((*(u8 *)(pI + 0x8854) == 0xF) && (*(u8 *)(pI + 0x8855) == 0xFF)) {
                pSt[4] = 3;
                pSt[5] = 0;
                break;
            }
            wtmp = id_s * 8;
            if (Item_info[wtmp] >= total_num) {
                setItemWorkNum(*(volatile u8 *)(pSt + 0xD), total_num);
                setItemWork(pSt[0xC], 0, 0, 0);
                drawItemIcon((pSt[0xC] >> 1) + pSt[0xC]);
            } else {
                setItemWorkNum(*(volatile u8 *)(pSt + 0xD), Item_info[wtmp]);
                {
                    u8 *pI2;
                    pI2 = pG + pSt[0xC] * 4;
                    *(u8 *)(pI2 + 0x8855) = total_num - Item_info[wtmp];
                }
            }
            pSt[4] = 1;
            pSt[5] = 0;
            pSt[6] = 1;
            setItemMoveVector(1);
        }
        break;
    }
    case 7: {
        u32 t7;
        CdRead(0xAC, (u32 *) 0x801A0000, 0, D_80011BA8);
        {
            u8 *pI;
            u8 *pI2;
            pI = pG + pSt[0xC] * 4;
            pI2 = pG + pSt[0xD] * 4;
            wtmp = *(u8 *)(pI + 0x8854);
            t7 = *(u8 *)(pI2 + 0x8854); *(u8 *)(pI + 0x8854) = t7 - 0xF;
        }
        if (pSt[8] == pSt[0xC]) {
            u8 *pI;
            pI = pG + pSt[8] * 4;
            pSt[0xA] = *(u8 *)(pI + 0x8854);
        }
        {
            u8 *pI;
            pI = pG + pSt[0xD] * 4;
            *(u8 *)(pI + 0x8854) = wtmp + 0xF;
        }
        {
            u8 *pI;
            u8 *pI2;
            pI = pG + pSt[0xC] * 4;
            pI2 = pG + pSt[0xD] * 4;
            wtmp = *(u8 *)(pI + 0x8855);
            *(u8 *)(pI + 0x8855) = *(u8 *)(pI2 + 0x8855);
        }
        {
            u8 *pI;
            pI = pG + pSt[0xD] * 4;
            *(u8 *)(pI + 0x8855) = wtmp;
        }
        {
            u8 *pI;
            pI = pG + pSt[0xD] * 4;
            if (*(u8 *)(pI + 0x8855) != 0) {
                statusLoadItemIcon((pSt[0xD] >> 1) + pSt[0xD], (u32 *) (0x801A0000 + pSt[0x27] * 1200));
            } else {
                setItemWork(pSt[0xD], 0, 0, 0);
                drawItemIcon((pSt[0xD] >> 1) + pSt[0xD]);
            }
        }
        pSt[4] = 1;
        pSt[6] = 0;
        pSt[5] = 0;
        setItemMoveVector(0);
        break;
    }
    case 8: {
        CdRead(0xAC, (u32 *) 0x801A0000, 0, D_80011BA8);
        statusLoadItemIcon((pSt[0xC] >> 1) + pSt[0xC], (u32 *) (0x801A0000 + pSt[0x27] * 1200));
        {
            u8 *pI;
            u8 *pI2;
            pI = pG + pSt[0xD] * 4;
            pI2 = pG + pSt[0xC] * 4;
            wtmp = *(u8 *)(pI + 0x8854);
            *(u8 *)(pI + 0x8854) = *(u8 *)(pI2 + 0x8854) - 0xF;
        }
        if (pSt[8] == pSt[0xD]) {
            u8 *pI;
            pI = pG + pSt[8] * 4;
            pSt[0xA] = *(u8 *)(pI + 0x8854);
        }
        {
            u8 *pI;
            pI = pG + pSt[0xC] * 4;
            *(u8 *)(pI + 0x8854) = wtmp + 0xF;
        }
        {
            u8 *pI;
            u8 *pI2;
            pI = pG + pSt[0xC] * 4;
            pI2 = pG + pSt[0xD] * 4;
            wtmp = *(u8 *)(pI + 0x8855);
            *(u8 *)(pI + 0x8855) = *(u8 *)(pI2 + 0x8855);
        }
        {
            u8 *pI;
            pI = pG + pSt[0xD] * 4;
            *(u8 *)(pI + 0x8855) = wtmp;
        }
        {
            u8 *pI;
            pI = pG + pSt[0xC] * 4;
            if (*(u8 *)(pI + 0x8855) != 0) {
                statusLoadItemIcon((pSt[0xC] >> 1) + pSt[0xC], (u32 *) (0x801A0000 + pSt[0x27] * 1200));
            } else {
                setItemWork(pSt[0xC], 0, 0, 0);
                drawItemIcon((pSt[0xC] >> 1) + pSt[0xC]);
            }
        }
        pSt[4] = 1;
        pSt[6] = 0;
        pSt[5] = 0;
        setItemMoveVector(1);
        break;
    }
    case 9: {
        CdRead(0xAC, (u32 *) 0x801A0000, 0, D_80011BA8);
        {
            u8 *pI;
            u8 *pI2;
            pI2 = pG + pSt[0xD] * 4;
            if (*(u8 *)(pI2 + 0x8854) == 0x24) {
                wtmp = 0x19;
            }
            if (*(u8 *)(pI2 + 0x8854) == 0x25) {
                wtmp = 0x1A;
            }
            pI = pG + pSt[0xC] * 4;
            if (*(u8 *)(pI + 0x8855) < 7) {
                *(u8 *)(pI + 0x8854) = wtmp;
                statusLoadItemIcon((pSt[0xC] >> 1) + pSt[0xC], (u32 *) (0x801A0000 + pSt[0x27] * 1200));
                setItemWork(pSt[0xD], 0, 0, 0);
                drawItemIcon((pSt[0xD] >> 1) + pSt[0xD]);
            } else {
                *(u8 *)(pI + 0x8855) = *(u8 *)(pI + 0x8855) - 6;
                {
                    u8 *pI3;
                    pI3 = pG + pSt[0xD] * 4;
                    *(u8 *)(pI3 + 0x8854) = wtmp;
                }
                {
                    u8 *pI3;
                    pI3 = pG + pSt[0xD] * 4;
                    *(u8 *)(pI3 + 0x8855) = 6;
                }
                statusLoadItemIcon((pSt[0xD] >> 1) + pSt[0xD], (u32 *) (0x801A0000 + pSt[0x27] * 1200));
            }
        }
        setItemMoveVector(0);
        pSt[4] = 1;
        pSt[6] = 0;
        pSt[5] = 0;
        break;
    }
    case 10: {
        CdRead(0xAC, (u32 *) 0x801A0000, 0, D_80011BA8);
        {
            u8 *pI;
            u8 *pI2;
            pI2 = pG + pSt[0xC] * 4;
            if (*(u8 *)(pI2 + 0x8854) == 0x24) {
                wtmp = 0x19;
            }
            if (*(u8 *)(pI2 + 0x8854) == 0x25) {
                wtmp = 0x1A;
            }
            pI = pG + pSt[0xD] * 4;
            if (*(u8 *)(pI + 0x8855) < 7) {
                *(u8 *)(pI + 0x8854) = wtmp;
                statusLoadItemIcon((pSt[0xD] >> 1) + pSt[0xD], (u32 *) (0x801A0000 + pSt[0x27] * 1200));
                setItemWork(pSt[0xC], 0, 0, 0);
                drawItemIcon((pSt[0xC] >> 1) + pSt[0xC]);
            } else {
                *(u8 *)(pI + 0x8855) = *(u8 *)(pI + 0x8855) - 6;
                {
                    u8 *pI3;
                    pI3 = pG + pSt[0xC] * 4;
                    *(u8 *)(pI3 + 0x8854) = wtmp;
                }
                {
                    u8 *pI3;
                    pI3 = pG + pSt[0xC] * 4;
                    *(u8 *)(pI3 + 0x8855) = 6;
                }
                statusLoadItemIcon((pSt[0xC] >> 1) + pSt[0xC], (u32 *) (0x801A0000 + pSt[0x27] * 1200));
            }
        }
        setItemMoveVector(0);
        pSt[4] = 1;
        pSt[6] = 0;
        pSt[5] = 0;
        break;
    }
    case 11: {
        u8 *pItem;
        if (pSt[5] == 0) {
            mojiSetMessage(0xAF0010, 0xE400, 0xB, 0);
            pSt[5]++;
        } else {
            if ((gMessageFlags & 0x80) == 0) {
                if ((gMessageFlags & 1) == 0) {
                    pSt[4] = 4;
                } else {
                    pSt[6] = 0;
                    pSt[5] = 0;
                    pSt[4] = 0;
                }
            }
        }
        pItem = pG + pSt[0xD] * 4;
        statusDrawItemCursor(*(u8 *)(pItem + 0x8856));
        break;
    }
    }
}
