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
    u8 pad212C[0x84C4 - 0x212C];
    u8 Max_item_num;
    u8 pad84C5[0x8854 - 0x84C5];
    ITEM_WORK Item_work[10];
    u8 pad887C[4];
    ITEM_WORK Item_boxwork[64];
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
    u8 Ibox_sel;
    u8 Ibox_moxe;
    u8 pad26[0x50 - 0x26];
    s16 Itembox_pos_x;
    s16 Itembox_pos_y;
} STATUS;

extern GLOBAL gGame;
extern STATUS gStatus;
extern s32 gSystemFlg;
extern s32 gKeyTrigger;
extern u8 gStatusExitFlg;
extern u8 gStatusSubRoutine;
extern s8 gStatusIboxScrollOffset;
extern u8 gMessageFlags;

void stageSoundEffect(s32 arg0, s32 arg1);
void drawItemName(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void loadImageTile(u32 arg0, u32 arg1, s32 arg2);
void exchangeInventoryAndBoxItem(void);
void drawItemListCursor(s32 arg0);

/**
 * Handles the status-screen item box interaction: moves the inventory cursor,
 * scrolls the 64-slot box list, and exchanges the selected inventory and box items.
 */
void statusScreenItemBox(void) {
    STATUS *status;
    GLOBAL *game;
    u32 prevCursor;
    s32 i;
    u32 itemId;
    u32 bottomItemId;
    s32 nameY;
    s32 nameY2;
    s32 nameY3;

    status = &gStatus;
    game = &gGame;

    switch (status->Sub_rtn1) {
    case 0: {
        u32 cursor;

        cursor = status->Icursol_main;
        prevCursor = (u8)cursor;
        if (gSystemFlg < 0) {
            if ((game->Padd1 & 0x2000) != 0) {
                if ((u8)cursor < game->Max_item_num - 1) {
                    if (game->Item_work[(u8)cursor].Size == 1) {
                        status->Icursol_main = cursor + 1;
                    }
                    status->Icursol_main++;
                }
            }
            if ((game->Padd1 & 0x8000) != 0) {
                u32 cursor;

                cursor = status->Icursol_main;
                if (((u8)cursor != 0) && ((u8)cursor != 10)) {
                    if (game->Item_work[(u8)cursor].Size == 2) {
                        if ((u8)cursor == 1) {
                            status->Icursol_main = cursor + 1;
                        } else {
                            status->Icursol_main = cursor - 1;
                        }
                    }
                    status->Icursol_main--;
                }
            }
            if ((game->Padd1 & 0x4000) != 0) {
                cursor = status->Icursol_main;
                if ((u8)cursor < game->Max_item_num - 2) {
                    status->Icursol_main = cursor + 2;
                } else if ((u8)cursor == 10) {
                    status->Icursol_main = 1;
                }
            }
            if ((game->Padd1 & 0x1000) != 0) {
                cursor = status->Icursol_main;
                if ((u8)cursor >= 2 && (u8)cursor != 10) {
                    status->Icursol_main = cursor - 2;
                } else {
                    status->Sub_rtn0--;
                    prevCursor = 10;
                }
            }
            if (prevCursor != status->Icursol_main) {
                stageSoundEffect(0x04040000, 0);
            }
        }
        if ((game->Key_trg & 0x1000) != 0) {
            stageSoundEffect(0x04060000, 0);
            status->Sub_rtn1 = 1;
            goto fin;
        }
        if ((game->Key_trg & 0x2000) != 0) {
            stageSoundEffect(0x04050000, 0);
            status->Sub_rtn0 = 0;
            goto fin;
        }
        if (((gKeyTrigger & 0x4000) != 0) && (gStatusExitFlg == 1)) {
            stageSoundEffect(0x04050000, 0);
            gStatusSubRoutine = 1;
        }
        break;
    }
    case 1: {
        if (gSystemFlg < 0) {
            if ((game->Padd1 & 0x1000) != 0) {
                stageSoundEffect(0x02140000, 0);
                status->Sub_rtn1 = 2;
                itemId = game->Item_boxwork[(status->Ibox_sel - 1) & 0x3F].Id;
                loadImageTile(7, itemId, itemId * 0x4B0 + 0x8019C000);
                goto fin;
            }
            if ((game->Padd1 & 0x4000) != 0) {
                stageSoundEffect(0x02140000, 0);
                status->Sub_rtn1 = 3;
                itemId = game->Item_boxwork[(status->Ibox_sel + 5) & 0x3F].Id;
                loadImageTile(7, itemId, itemId * 0x4B0 + 0x8019C000);
                goto fin;
            }
            if ((game->Padd1 & 0x4) != 0) {
                s32 nextBoxSel;
                stageSoundEffect(0x04060000, 0);
                nextBoxSel = status->Ibox_sel - 5;
                status->Ibox_sel = nextBoxSel & 0x3F; goto draw5;
            }
            if ((game->Padd1 & 0x8) != 0) {
                s32 nextBoxSel;
                stageSoundEffect(0x04060000, 0);
                nextBoxSel = status->Ibox_sel + 5;
                status->Ibox_sel = nextBoxSel & 0x3F; goto draw5;
            }
        }
        if ((game->Key_trg & 0x2000) != 0) {
            stageSoundEffect(0x04050000, 0);
            status->Sub_rtn1 = 0;
            goto fin;
        }
        if ((game->Key_trg & 0x1000) != 0) {
            stageSoundEffect(0x04060000, 0);
            status->Sub_rtn1 = 4;
            goto fin;
        }
        break;
    }
    case 2: {
        u32 scrollTimer;

        status->Exit_flg = 0;
        scrollTimer = status->Sub_rtn2;
        status->Sub_rtn2 = scrollTimer + 1;
        if ((u8)scrollTimer >= 6) {
            s32 nextBoxSel;
            if ((game->Padd1 & 0x1000) == 0) {
                status->Sub_rtn1 = 1;
            } else {
                stageSoundEffect(0x02140000, 0);
            }
            status->Ibox_moxe = 0;
            status->Sub_rtn2 = 0;
            nextBoxSel = status->Ibox_sel - 1;
        status->Ibox_sel = nextBoxSel & 0x3F;
draw5:
            itemId = game->Item_boxwork[(status->Ibox_sel - 1) & 0x3F].Id;
            loadImageTile(7, itemId, itemId * 0x4B0 + 0x8019C000);
            for (i = 0; i < 5; i++) {
                itemId = game->Item_boxwork[(status->Ibox_sel + i) & 0x3F].Id;
                loadImageTile(i * 3 + 10, itemId, itemId * 0x4B0 + 0x8019C000);
            }
        } else {
            status->Ibox_moxe += 3;
        }
        if ((game->Item_boxwork[(status->Ibox_sel - 1) & 0x3F].Id) != 0) {
            nameY = gStatusIboxScrollOffset + 9;
            drawItemName(status->Itembox_pos_x + 7, status->Itembox_pos_y + nameY, 6, game->Item_boxwork[(status->Ibox_sel - 1) & 0x3F].Id);
        } else {
            nameY2 = gStatusIboxScrollOffset + 9;
            drawItemName(status->Itembox_pos_x + 7, status->Itembox_pos_y + nameY2, 6, 100);
        }
        break;
    }
    case 3: {
        u32 scrollTimer;

        status->Exit_flg = 0;
        scrollTimer = status->Sub_rtn2;
        status->Sub_rtn2 = scrollTimer + 1;
        if ((u8)scrollTimer >= 6) {
            if ((game->Padd1 & 0x4000) == 0) {
                status->Sub_rtn1 = 1;
            } else {
                stageSoundEffect(0x02140000, 0);
            }
            status->Ibox_moxe = 0;
            status->Sub_rtn2 = 0;
            status->Ibox_sel = (status->Ibox_sel + 1) & 0x3F;
            itemId = game->Item_boxwork[(status->Ibox_sel + 5) & 0x3F].Id;
            loadImageTile(7, itemId, itemId * 0x4B0 + 0x8019C000);
            for (i = 0; i < 5; i++) {
                itemId = game->Item_boxwork[(status->Ibox_sel + i) & 0x3F].Id;
                loadImageTile(i * 3 + 10, itemId, itemId * 0x4B0 + 0x8019C000);
            }
        } else {
            status->Ibox_moxe -= 3;
        }
        bottomItemId = game->Item_boxwork[(status->Ibox_sel + 5) & 0x3F].Id;
        if (bottomItemId == 0) {
            bottomItemId = 100;
        }
        nameY3 = gStatusIboxScrollOffset + 0x81;
        drawItemName(status->Itembox_pos_x + 7, status->Itembox_pos_y + nameY3, 6, bottomItemId);
        break;
    }
    case 4: {
        status->Exit_flg = 0;
        status->Sub_rtn1 = 0;
        exchangeInventoryAndBoxItem();
        break;
    }
    case 5: {
        status->Exit_flg = 0;
        if ((gMessageFlags & 0x80) == 0) {
            status->Sub_rtn1 = 1;
        }
        goto end;
    }
    default:
        break;
    }
fin:
    drawItemName(0x10, 0xAF, 6, game->Item_work[status->Icursol_main].Id);
end:
    drawItemListCursor(game->Item_work[status->Icursol_main].Size);
}
