extern u8 gStatus[];
extern u8 gItemMenuState;
extern u8 gInvSlotCur;
extern u8 gStatusExitFlg;
typedef struct { u8 val; u8 pad[3]; } SD4A3C;
extern SD4A3C Inventory[];
extern s32 D_80011BE8[];
extern u8 gItemDataSectorHi;
extern u16 gItemDataSectorLo;
extern s16 Cd_file_no;
extern s32 Cd_Fsize;
extern s32 Cd_Fsector;
extern u8 Cd_Fsum;
extern s16 gTimVramXCursor;
extern u8 gCdFsumTable[];
extern u8 gMessageFlags;
extern u8 gItemEventFlagTbl[];
extern u8 gItemEventFlags[];
extern s32 D_80011BE0[];

void drawStatusItemPrim(s32 arg0);
void drawWindowFrame(s32 arg0);
s32 CdRead(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Mapping_tim(s32 arg0);
void initWindowFramePrims(s32 arg0);
void initItemIconPrims(s32 arg0);
s32 mojiSetMessage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void stageSoundEffect(s32 arg0, s32 arg1);
void setFlagBit(s32 arg0, u32 arg1);

/**
 * Per-frame update of the item-use effect in the inventory menu: state 0 queues the item's icon TIM
 * and sound and resets the status window, states 1-12 slide the window fields
 * (0x38/0x3A/0x40/0x48/0x4E) a few pixels per frame, and state 7 waits for the sound to finish before
 * setting the used item's event flag.
 */
void itemUseEffect(void) {
    u8 *pStatus;
    s32 itemId;
    s32 seId;
    s32 temp_a2_2;

    pStatus = gStatus;
    itemId = Inventory[gInvSlotCur].val;
    seId = itemId + 0x10;
    gStatusExitFlg = 0;
    switch (gItemMenuState) {
    case 0:
        Cd_file_no = 0xAA;
        Cd_Fsize = 0x3000;
        Cd_Fsector = (gItemDataSectorHi << 16) + gItemDataSectorLo;
        Cd_Fsector += Inventory[pStatus[0xC]].val * 6;
        Cd_Fsum = gCdFsumTable[Inventory[pStatus[0xC]].val];
        CdRead(0xAA, 0x801A0000, 2, (s32)D_80011BE0);
        gTimVramXCursor = 0x817;
        Mapping_tim(0x801A0000);
        initWindowFramePrims(0);
        initItemIconPrims(0);
        *(u16 *)((s8 *)pStatus + 0x4E) = 0x102;
        pStatus[5] = 0;
        pStatus[4]++;
        /* fallthrough */
    case 1:
        *(u16 *)((s8 *)pStatus + 0x38) -= 12;
        /* fallthrough */
    case 2:
        if (++pStatus[5] >= 5) {
            pStatus[5] = 0;
            pStatus[4]++;
        }
        *(u16 *)((s8 *)pStatus + 0x38) += 6;
        *(u16 *)((s8 *)pStatus + 0x3A) += 8;
        *(u16 *)((s8 *)pStatus + 0x48) += 8;
        *(u16 *)((s8 *)pStatus + 0x40) -= 6;
        break;
    case 3:
        if (++pStatus[5] >= 7) {
            pStatus[5] = 0;
            pStatus[4]++;
        }
        *(u16 *)((s8 *)pStatus + 0x4E) -= 0xF;
        break;
    case 4:
        *(u16 *)((s8 *)pStatus + 0x4E) -= 0xF;
        *(u16 *)((s8 *)pStatus + 0x38) -= 12;
        /* fallthrough */
    case 5:
        if (++pStatus[5] >= 5) {
            pStatus[5] = 0;
            pStatus[4]++;
        }
        *(u16 *)((s8 *)pStatus + 0x38) += 6;
        *(u16 *)((s8 *)pStatus + 0x3A) -= 8;
        break;
    case 6:
        if (++pStatus[5] >= 9) {
            mojiSetMessage(0xAF0010, 0xE400, seId, 0);
            pStatus[4]++;
        }
        break;
    case 7:
        if ((gMessageFlags & 0x80) == 0) {
            stageSoundEffect(0x04050000, 0);
            setFlagBit((s32)gItemEventFlags, gItemEventFlagTbl[itemId * 8]);
            pStatus[4] = 8;
            pStatus[5] = 0;
        }
        break;
    case 8:
        *(u16 *)((s8 *)pStatus + 0x38) -= 12;
        /* fallthrough */
    case 9:
        if (++pStatus[5] >= 5) {
            pStatus[5] = 0;
            pStatus[4]++;
        }
        *(u16 *)((s8 *)pStatus + 0x38) += 6;
        *(u16 *)((s8 *)pStatus + 0x3A) += 8;
        break;
    case 10:
        if (++pStatus[5] >= 7) {
            pStatus[5] = 0;
            pStatus[4]++;
        }
        *(u16 *)((s8 *)pStatus + 0x4E) += 0xF;
        break;
    case 11:
        *(u16 *)((s8 *)pStatus + 0x4E) += 0xF;
        *(u16 *)((s8 *)pStatus + 0x38) -= 12;
        /* fallthrough */
    case 12:
        if (++pStatus[5] >= 5) {
            pStatus[5] = 0;
            pStatus[4]++;
        }
        *(u16 *)((s8 *)pStatus + 0x38) += 6;
        *(u16 *)((s8 *)pStatus + 0x3A) -= 8;
        *(u16 *)((s8 *)pStatus + 0x40) += 6;
        break;
    case 13:
        pStatus[4] = 0;
        pStatus[3] = 0;
        pStatus[2] = 0;
        pStatus[5] = 0;
        break;
    }
    drawStatusItemPrim(0);
    drawWindowFrame(0);
}
