/* identical to setSpecialPlayerItems in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_specialItemId;
extern u8 g_specialItemNum;
extern u8 g_specialItemSize;
extern u8 gGpuWork;
extern u8 D_800CE59A;
extern u8 D_800CE59B;
extern u8 D_800D4664;
extern u8 D_800D480C;
extern u8 g_statusScreenWork;
extern u8 gEquipItemNo;
extern u8 g_fileEquipItemId;
void setBitFlag(void *arg0, s32 arg1);
void clearBitFlag(void *arg0, s32 arg1);
s32 checkBitFlag(void *arg0, s32 arg1);
/**
 * Swaps the player's item list for the fixed item set of the special characters
 * (player ids 0xE and 0xF): backs up the eleven item slots and the max item count,
 * installs the preset items, and on leaving restores the item list, the max item
 * count, the equipped item index/id and resets the list cursor.
 */
void setSpecialPlayerItems(s32 plId) {
    u8 *pG;
    u8 *pItem;
u8 *__repair_phase_ptr;
    u8 *pSt;
    u32 itemIdx;
    s32 presetBase;
    s32 presetOfs;
    u8 equipNo;
    pG = &gGpuWork;
    pSt = &g_statusScreenWork;
    itemIdx = 0;
    if ((u32) (plId - 0xE) < 2U) {
        D_800CE59A = gEquipItemNo;
        D_800CE59B = D_800D4664;
        setBitFlag(&D_800D480C, 0x7FU);
        presetBase = 0xB;
        if (plId == 0xE) {
            g_fileEquipItemId = 3;
            gEquipItemNo = 0;
            presetBase = 0;
        } else {
            g_fileEquipItemId = 0;
            gEquipItemNo = 0x80;
        }
        pG[0x84C4] = 8;
        for (; itemIdx < 11; itemIdx++) {
            pItem = pG + itemIdx * 4;
            pItem[0x23FC] = pItem[0x8854];
            pItem[0x23FD] = pItem[0x8855];
            pItem[0x23FE] = pItem[0x8856];
            presetOfs = (presetBase + itemIdx) * 3;
            pItem[0x8854] = *(&g_specialItemId + presetOfs);
            pItem[0x8855] = *(&g_specialItemNum + presetOfs);
            pItem[0x8856] = *(&g_specialItemSize + presetOfs);
        }
    } else {
        if (checkBitFlag(&D_800D480C, 0x7FU) != 0) {
            for (; itemIdx < 10; itemIdx++) {
                __repair_phase_ptr = pG + itemIdx * 4;
                __repair_phase_ptr[0x8854] = __repair_phase_ptr[0x23FC];
                __repair_phase_ptr[0x8855] = __repair_phase_ptr[0x23FD];
                __repair_phase_ptr[0x8856] = __repair_phase_ptr[0x23FE];
            }
            pG[0x84C4] = pG[0x23FB];
            equipNo = pG[0x23FA];
            pSt[8] = equipNo;
            if (equipNo != 0x80) {
                pSt[0xA] = *(pG + (pG[0x23FA] << 2) + 0x8854);
            } else {
                pSt[0xA] = 0;
            }
            pG[0x887C] = (plId & 1) ? 0x30 : 0x2F;
            pG[0x887D] = 1;
            pG[0x887E] = 0;
        }
        clearBitFlag(&D_800D480C, 0x7FU);
    }
}
