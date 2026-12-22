extern u8 gGpuWork[];
extern u8 gStatusWork[];
extern u8 gStatusExitFlag;
extern s32 gSysFlag;
extern u8 gItemUseFlags;
extern u8 gItemDataTable[];
extern u8 D_80011BA8[];

void soundEffect(s32 arg0, s32 *arg1);
u32 checkItemMix(void);
void drawItemListCursor(u32 type);
void drawItemName(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u32 findInventorySlot(u32 arg0);
void moveItemIcon(u32 base, u32 object);
void clearItemIcon(u32 set_no);
void setInventoryItem(u32 no, u32 id, u32 num, u32 size);
void setItemWorkCount(u32 no, u32 num);
void loadStatusItemIcon(u32 set_no, u32 *data_addr);
void startMessage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u32 cdReadSectors(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);
void setItemMoveVector(u32 arg0);

/**
 * Per-frame update of the item/inventory screen.  pMenu[4] selects the state:
 * browsing the grid, animating a moved icon, compacting the inventory after a
 * move, using an item, combining two stacks, swapping two slots or reloading a
 * slot's icon.  pMenu[0xC] and pMenu[0xD] index the two item slots involved;
 * each slot is four bytes at pWork + 0x8854: item id, count, kind.
 */
void handleItemMenuState(void) {
    u8 *pWork;
    u8 *pMenu;
    u16 itemIdA;
    u32 itemIdB;
    u32 totalCount;
    s32 tmp;

    pWork = gGpuWork;
    pMenu = gStatusWork;
    {
        u8 *pSlotA = pWork + pMenu[0xC] * 4;
        u8 *pSlotB = pWork + pMenu[0xD] * 4;
        itemIdA = *(u8 *)(pSlotA + 0x8854);
        itemIdB = *(u8 *)(pSlotB + 0x8854);
        totalCount = *(u8 *)(pSlotA + 0x8855) + *(u8 *)(pSlotB + 0x8855);
    }
    gStatusExitFlag = 0;
    switch (pMenu[4]) {
    case 0: {
        /* Browse: the d-pad moves the cursor, the mix button runs checkItemMix,
         * the cancel button leaves; then redraw the cursor and the item name. */
        u8 *pSlot;
        u32 prevCursor;
        u32 curRaw;
        u32 cursor;
        curRaw = pMenu[0xD];
        prevCursor = (u8) curRaw;
        if (gSysFlag < 0) {
            if ((*(u16 *)(pWork + 0x211C) & 0x2000) != 0) {
                if ((s32) prevCursor < *(u8 *)(pWork + 0x84C4) - 1) {
                    pSlot = pWork + prevCursor * 4;
                    if (*(u8 *)(pSlot + 0x8856) == 1) {
                        pMenu[0xD] = curRaw + 1;
                    }
                    pMenu[0xD]++;
                }
            }
            if ((*(u16 *)(pWork + 0x211C) & 0x8000) != 0) {
                cursor = pMenu[0xD];
                if (((u8) cursor != 0) && ((u8) cursor != 10)) {
                    pSlot = pWork + (u8) cursor * 4;
                    if (*(u8 *)(pSlot + 0x8856) == 2) {
                        if ((u8) cursor == 1) {
                            pMenu[0xD] = cursor + 1;
                        } else {
                            pMenu[0xD] = cursor - 1;
                        }
                    }
                    pMenu[0xD]--;
                }
            }
            if ((*(u16 *)(pWork + 0x211C) & 0x4000) != 0) {
                u32 cursor;
                cursor = pMenu[0xD];
                if ((u8) cursor < *(u8 *)(pWork + 0x84C4) - 2) {
                    pMenu[0xD] = cursor + 2;
                } else if ((u8) cursor == 10) {
                    pMenu[0xD] = 1;
                }
            }
            if ((*(u16 *)(pWork + 0x211C) & 0x1000) != 0) {
                u32 cursor;
                cursor = pMenu[0xD];
                if ((u8) cursor != 10) {
                    if ((u8) cursor < 2) {
                        pMenu[0xD] = 10;
                    } else {
                        pMenu[0xD] = cursor - 2;
                    }
                }
            }
            if (prevCursor != pMenu[0xD]) {
                soundEffect(0x04040000, (s32 *) 0);
            }
        }
        if ((*(s32 *)(pWork + 0x2128) & 0x1000) != 0) {
            u32 newState;
            newState = checkItemMix();
            pMenu[4] = newState;
            if ((newState & 0xFF) != 0) {
                soundEffect(0x04060000, (s32 *) 0);
            } else {
                soundEffect(0x04070000, (s32 *) 0);
            }
        } else if ((*(s32 *)(pWork + 0x2128) & 0x2000) != 0) {
            soundEffect(0x04050000, (s32 *) 0);
            pMenu[2] = 1;
            pMenu[3] = 0;
            pMenu[4] = 0;
        }
        pSlot = pWork + pMenu[0xD] * 4;
        drawItemListCursor(*(u8 *)(pSlot + 0x8856));
        pSlot = pWork + pMenu[0xD] * 4;
        drawItemName(0x10, 0xAF, 2, *(u8 *)(pSlot + 0x8854));
        break;
    }
    case 1: {
        /* Icon move animation: step the icon for ten frames, then commit the
         * destination slot and go on to compaction. */
        u8 *pSlot;
        u32 timer;
        timer = pMenu[5];
        pMenu[5] = timer + 1;
        if (timer < 10) {
            pMenu[0x1E] += pMenu[0x1C];
            pMenu[0x1F] += pMenu[0x1D];
            pMenu[0x22] += pMenu[0x20];
            pMenu[0x23] += pMenu[0x21];
            pSlot = pWork + pMenu[0xD] * 4;
            drawItemListCursor(*(u8 *)(pSlot + 0x8856));
            break;
        }
        if (pMenu[6] != 0) {
            pMenu[0xC] = pMenu[0xD];
        }
        pMenu[0x23] = 0;
        pMenu[0x22] = 0;
        pMenu[0x1F] = 0;
        pMenu[0x1E] = 0;
        pMenu[0x21] = 0;
        pMenu[0x20] = 0;
        pMenu[0x1D] = 0;
        pMenu[0x1C] = 0;
        pMenu[5] = 0;
        pMenu[6] = 0;
        pMenu[4]++;
        break;
    }
    case 2: {
        /* Compaction after a move: shift the following inventory entries down
         * one slot with an icon animation, then return to browsing. */
        u8 *pSlot;
        u8 *pNextSlot;
        s32 emptySlot;
        s32 nextSlot;
        s32 nextIcon;
        s32 halfNext;
        pMenu[5]++;
        if ((pMenu[5] & 0xFF) < 4) {
            if (pMenu[6] == 0) {
                break;
            }
        } else {
            emptySlot = findInventorySlot(0);
            if ((u32) emptySlot < 9) {
                if (emptySlot < *(u8 *)(pWork + 0x84C4) - (s32) findInventorySlot(1)) {
                    nextSlot = emptySlot + 1;
                    halfNext = nextSlot / 2;
                    halfNext += 1;
                    nextIcon = halfNext + emptySlot;
                    moveItemIcon(nextIcon, (emptySlot / 2) + emptySlot);
                    pSlot = pWork + emptySlot * 4;
                    pNextSlot = pWork + nextSlot * 4;
                    *(u8 *)(pSlot + 0x8854) = *(u8 *)(pNextSlot + 0x8854);
                    *(u8 *)(pSlot + 0x8855) = *(u8 *)(pNextSlot + 0x8855);
                    *(u8 *)(pSlot + 0x8856) = *(u8 *)(pNextSlot + 0x8856);
                    pMenu[5] = 0;
                    if ((pMenu[8] & 0xFF) == nextSlot) {
                        pMenu[8]--;
                    }
                    clearItemIcon(nextIcon);
                    setInventoryItem(nextSlot, 0, 0, 0);
                    if (pMenu[6] == 0) {
                        break;
                    }
                }
            }
        }
        pMenu[2] = 4;
        pMenu[6] = 0;
        pMenu[5] = 0;
        pMenu[4] = 0;
        pMenu[3] = 0;
        break;
    }
    case 3: {
        /* Item-use message: start it once, then wait for the use flags. */
        u32 timer;
        timer = pMenu[5];
        pMenu[5] = timer + 1;
        if (timer == 0) {
            startMessage(0xAF0010, 0xE400, 2, 0);
            break;
        }
        if ((gItemUseFlags & 0x80) == 0) {
            pMenu[5] = 0;
            pMenu[4] = 0;
            pMenu[3] = 0;
            pMenu[2] = 0;
        }
        break;
    }
    case 4: {
        /* Reload the icon for the source slot after its item changed. */
        cdReadSectors(0xAC, (u32 *) 0x801A0000, 0, D_80011BA8);
        loadStatusItemIcon((pMenu[0xC] >> 1) + pMenu[0xC], (u32 *) (0x801A0000 + pMenu[0x27] * 1200));
        {
            u8 *pSlot;
            pSlot = pWork + pMenu[0xC] * 4;
            *(u8 *)(pSlot + 0x8854) = pMenu[0x26];
        }
        {
            u8 *pSlot;
            pSlot = pWork + pMenu[0xC] * 4;
            *(u8 *)(pSlot + 0x8855) = gItemDataTable[pMenu[0x26] * 8];
        }
        if (pMenu[0xC] == pMenu[8]) {
            pMenu[0xA] = pMenu[0x26];
        }
        if (pMenu[0xD] == pMenu[8]) {
            pMenu[8] = pMenu[0xC];
            pMenu[0xA] = pMenu[0x26];
        }
        setInventoryItem(pMenu[0xD], 0, 0, 0);
        clearItemIcon((pMenu[0xD] >> 1) + pMenu[0xD]);
        pMenu[4] = 1;
        pMenu[6] = 0;
        pMenu[5] = 0;
        setItemMoveVector(0);
        break;
    }
    case 5: {
        /* Combine the two stacks, capped at the item's max count. */
        {
            u8 *pSlot;
            pSlot = pWork + pMenu[0xC] * 4;
            if ((*(u8 *)(pSlot + 0x8855) == gItemDataTable[itemIdA * 8]) && (*(u8 *)(pSlot + 0x8854) < 0x14)) {
                pMenu[4] = 3;
                pMenu[5] = 0;
                break;
            }
        }
        {
            u8 *pSlot;
            pSlot = pWork + pMenu[0xC] * 4;
            if (!((*(u8 *)(pSlot + 0x8854) == 0xF) && (*(u8 *)(pSlot + 0x8855) == 0xFF))) {
                tmp = itemIdA * 8;
                if (gItemDataTable[tmp] >= totalCount) {
                    setItemWorkCount(*(volatile u8 *)(pMenu + 0xC), totalCount);
                    setInventoryItem(pMenu[0xD], 0, 0, 0);
                    clearItemIcon((pMenu[0xD] >> 1) + pMenu[0xD]);
                } else {
                    setItemWorkCount(*(volatile u8 *)(pMenu + 0xC), gItemDataTable[tmp]);
                    {
                        u8 *pSlot2;
                        pSlot2 = pWork + pMenu[0xD] * 4;
                        *(u8 *)(pSlot2 + 0x8855) = totalCount - gItemDataTable[tmp];
                    }
                }
                pMenu[4] = 1;
                pMenu[6] = 0;
                pMenu[5] = 0;
                setItemMoveVector(0);
            } else {
                pMenu[4] = 3;
                pMenu[5] = 0;
            }
        }
        break;
    }
    case 6: {
        /* The same combine, with the roles of the two slots reversed. */
        {
            u8 *pSlot;
            pSlot = pWork + pMenu[0xD] * 4;
            if ((*(u8 *)(pSlot + 0x8855) == gItemDataTable[itemIdB * 8]) && (*(u8 *)(pSlot + 0x8854) < 0x14)) {
                pMenu[4] = 3;
                pMenu[5] = 0;
                break;
            }
        }
        {
            u8 *pSlot;
            pSlot = pWork + pMenu[0xD] * 4;
            if ((*(u8 *)(pSlot + 0x8854) == 0xF) && (*(u8 *)(pSlot + 0x8855) == 0xFF)) {
                pMenu[4] = 3;
                pMenu[5] = 0;
                break;
            }
            tmp = itemIdB * 8;
            if (gItemDataTable[tmp] >= totalCount) {
                setItemWorkCount(*(volatile u8 *)(pMenu + 0xD), totalCount);
                setInventoryItem(pMenu[0xC], 0, 0, 0);
                clearItemIcon((pMenu[0xC] >> 1) + pMenu[0xC]);
            } else {
                setItemWorkCount(*(volatile u8 *)(pMenu + 0xD), gItemDataTable[tmp]);
                {
                    u8 *pSlot2;
                    pSlot2 = pWork + pMenu[0xC] * 4;
                    *(u8 *)(pSlot2 + 0x8855) = totalCount - gItemDataTable[tmp];
                }
            }
            pMenu[4] = 1;
            pMenu[5] = 0;
            pMenu[6] = 1;
            setItemMoveVector(1);
        }
        break;
    }
    case 7: {
        /* Swap the two slots' items, then reload the affected icon. */
        u32 idTmp;
        cdReadSectors(0xAC, (u32 *) 0x801A0000, 0, D_80011BA8);
        {
            u8 *pSlot;
            u8 *pSlot2;
            pSlot = pWork + pMenu[0xC] * 4;
            pSlot2 = pWork + pMenu[0xD] * 4;
            tmp = *(u8 *)(pSlot + 0x8854);
            idTmp = *(u8 *)(pSlot2 + 0x8854); *(u8 *)(pSlot + 0x8854) = idTmp - 0xF;
        }
        if (pMenu[8] == pMenu[0xC]) {
            u8 *pSlot;
            pSlot = pWork + pMenu[8] * 4;
            pMenu[0xA] = *(u8 *)(pSlot + 0x8854);
        }
        {
            u8 *pSlot;
            pSlot = pWork + pMenu[0xD] * 4;
            *(u8 *)(pSlot + 0x8854) = tmp + 0xF;
        }
        {
            u8 *pSlot;
            u8 *pSlot2;
            pSlot = pWork + pMenu[0xC] * 4;
            pSlot2 = pWork + pMenu[0xD] * 4;
            tmp = *(u8 *)(pSlot + 0x8855);
            *(u8 *)(pSlot + 0x8855) = *(u8 *)(pSlot2 + 0x8855);
        }
        {
            u8 *pSlot;
            pSlot = pWork + pMenu[0xD] * 4;
            *(u8 *)(pSlot + 0x8855) = tmp;
        }
        {
            u8 *pSlot;
            pSlot = pWork + pMenu[0xD] * 4;
            if (*(u8 *)(pSlot + 0x8855) != 0) {
                loadStatusItemIcon((pMenu[0xD] >> 1) + pMenu[0xD], (u32 *) (0x801A0000 + pMenu[0x27] * 1200));
            } else {
                setInventoryItem(pMenu[0xD], 0, 0, 0);
                clearItemIcon((pMenu[0xD] >> 1) + pMenu[0xD]);
            }
        }
        pMenu[4] = 1;
        pMenu[6] = 0;
        pMenu[5] = 0;
        setItemMoveVector(0);
        break;
    }
    case 8: {
        /* The same swap, with the roles of the two slots reversed. */
        cdReadSectors(0xAC, (u32 *) 0x801A0000, 0, D_80011BA8);
        loadStatusItemIcon((pMenu[0xC] >> 1) + pMenu[0xC], (u32 *) (0x801A0000 + pMenu[0x27] * 1200));
        {
            u8 *pSlot;
            u8 *pSlot2;
            pSlot = pWork + pMenu[0xD] * 4;
            pSlot2 = pWork + pMenu[0xC] * 4;
            tmp = *(u8 *)(pSlot + 0x8854);
            *(u8 *)(pSlot + 0x8854) = *(u8 *)(pSlot2 + 0x8854) - 0xF;
        }
        if (pMenu[8] == pMenu[0xD]) {
            u8 *pSlot;
            pSlot = pWork + pMenu[8] * 4;
            pMenu[0xA] = *(u8 *)(pSlot + 0x8854);
        }
        {
            u8 *pSlot;
            pSlot = pWork + pMenu[0xC] * 4;
            *(u8 *)(pSlot + 0x8854) = tmp + 0xF;
        }
        {
            u8 *pSlot;
            u8 *pSlot2;
            pSlot = pWork + pMenu[0xC] * 4;
            pSlot2 = pWork + pMenu[0xD] * 4;
            tmp = *(u8 *)(pSlot + 0x8855);
            *(u8 *)(pSlot + 0x8855) = *(u8 *)(pSlot2 + 0x8855);
        }
        {
            u8 *pSlot;
            pSlot = pWork + pMenu[0xD] * 4;
            *(u8 *)(pSlot + 0x8855) = tmp;
        }
        {
            u8 *pSlot;
            pSlot = pWork + pMenu[0xC] * 4;
            if (*(u8 *)(pSlot + 0x8855) != 0) {
                loadStatusItemIcon((pMenu[0xC] >> 1) + pMenu[0xC], (u32 *) (0x801A0000 + pMenu[0x27] * 1200));
            } else {
                setInventoryItem(pMenu[0xC], 0, 0, 0);
                clearItemIcon((pMenu[0xC] >> 1) + pMenu[0xC]);
            }
        }
        pMenu[4] = 1;
        pMenu[6] = 0;
        pMenu[5] = 0;
        setItemMoveVector(1);
        break;
    }
    case 9: {
        /* Move up to six units of a stack into the other slot, converting the
         * item id (0x24/0x25 become 0x19/0x1A), then reload the icon. */
        cdReadSectors(0xAC, (u32 *) 0x801A0000, 0, D_80011BA8);
        {
            u8 *pSlot;
            u8 *pSlot2;
            pSlot2 = pWork + pMenu[0xD] * 4;
            if (*(u8 *)(pSlot2 + 0x8854) == 0x24) {
                tmp = 0x19;
            }
            if (*(u8 *)(pSlot2 + 0x8854) == 0x25) {
                tmp = 0x1A;
            }
            pSlot = pWork + pMenu[0xC] * 4;
            if (*(u8 *)(pSlot + 0x8855) < 7) {
                *(u8 *)(pSlot + 0x8854) = tmp;
                loadStatusItemIcon((pMenu[0xC] >> 1) + pMenu[0xC], (u32 *) (0x801A0000 + pMenu[0x27] * 1200));
                setInventoryItem(pMenu[0xD], 0, 0, 0);
                clearItemIcon((pMenu[0xD] >> 1) + pMenu[0xD]);
            } else {
                *(u8 *)(pSlot + 0x8855) = *(u8 *)(pSlot + 0x8855) - 6;
                {
                    u8 *pSlot3;
                    pSlot3 = pWork + pMenu[0xD] * 4;
                    *(u8 *)(pSlot3 + 0x8854) = tmp;
                }
                {
                    u8 *pSlot3;
                    pSlot3 = pWork + pMenu[0xD] * 4;
                    *(u8 *)(pSlot3 + 0x8855) = 6;
                }
                loadStatusItemIcon((pMenu[0xD] >> 1) + pMenu[0xD], (u32 *) (0x801A0000 + pMenu[0x27] * 1200));
            }
        }
        setItemMoveVector(0);
        pMenu[4] = 1;
        pMenu[6] = 0;
        pMenu[5] = 0;
        break;
    }
    case 10: {
        /* The same six-unit transfer, with the roles of the two slots reversed. */
        cdReadSectors(0xAC, (u32 *) 0x801A0000, 0, D_80011BA8);
        {
            u8 *pSlot;
            u8 *pSlot2;
            pSlot2 = pWork + pMenu[0xC] * 4;
            if (*(u8 *)(pSlot2 + 0x8854) == 0x24) {
                tmp = 0x19;
            }
            if (*(u8 *)(pSlot2 + 0x8854) == 0x25) {
                tmp = 0x1A;
            }
            pSlot = pWork + pMenu[0xD] * 4;
            if (*(u8 *)(pSlot + 0x8855) < 7) {
                *(u8 *)(pSlot + 0x8854) = tmp;
                loadStatusItemIcon((pMenu[0xD] >> 1) + pMenu[0xD], (u32 *) (0x801A0000 + pMenu[0x27] * 1200));
                setInventoryItem(pMenu[0xC], 0, 0, 0);
                clearItemIcon((pMenu[0xC] >> 1) + pMenu[0xC]);
            } else {
                *(u8 *)(pSlot + 0x8855) = *(u8 *)(pSlot + 0x8855) - 6;
                {
                    u8 *pSlot3;
                    pSlot3 = pWork + pMenu[0xC] * 4;
                    *(u8 *)(pSlot3 + 0x8854) = tmp;
                }
                {
                    u8 *pSlot3;
                    pSlot3 = pWork + pMenu[0xC] * 4;
                    *(u8 *)(pSlot3 + 0x8855) = 6;
                }
                loadStatusItemIcon((pMenu[0xC] >> 1) + pMenu[0xC], (u32 *) (0x801A0000 + pMenu[0x27] * 1200));
            }
        }
        setItemMoveVector(0);
        pMenu[4] = 1;
        pMenu[6] = 0;
        pMenu[5] = 0;
        break;
    }
    case 11: {
        /* Use an item: show its message, then either reload (state 4) or
         * return to browsing. */
        u8 *pSlot;
        if (pMenu[5] == 0) {
            startMessage(0xAF0010, 0xE400, 0xB, 0);
            pMenu[5]++;
        } else {
            if ((gItemUseFlags & 0x80) == 0) {
                if ((gItemUseFlags & 1) == 0) {
                    pMenu[4] = 4;
                } else {
                    pMenu[6] = 0;
                    pMenu[5] = 0;
                    pMenu[4] = 0;
                }
            }
        }
        pSlot = pWork + pMenu[0xD] * 4;
        drawItemListCursor(*(u8 *)(pSlot + 0x8856));
        break;
    }
    }
}
