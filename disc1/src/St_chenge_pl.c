extern u8 gPlayerChangeItemTable;
extern u8 D_800A93D1;
extern u8 D_800A93D2;
extern u8 gGame;
extern u8 gSavedEquipNo;
extern u8 gSavedSlotCount;
extern u8 gInventorySlotCount;
extern u8 Common_flg;
extern u8 gStatus;
extern u8 gEquipNo;
extern u8 gEquipItemId;
void setFlagBit(void *arg0, s32 arg1);
void clearFlagBit(void *arg0, s32 arg1);
s32 isEventFlagSet(void *arg0, s32 arg1);

/**
 * Swaps or restores player-specific inventory/state data when switching between player characters
 * during a stage change (changeType 0xE/0xF selects PL0/PL1 setup).
 */
void St_chenge_pl(s32 changeType) {
    u8 *game;
    u8 *slot;
u8 *__repair_phase_ptr;
    u8 *status;
    u32 idx;
    s32 tableBase;
    s32 entryOffset;
    u8 savedId;
    game = &gGame;
    status = &gStatus;
    idx = 0;
    if ((u32) (changeType - 0xE) < 2U) {
        gSavedEquipNo = gEquipNo;
        gSavedSlotCount = gInventorySlotCount;
        setFlagBit(&Common_flg, 0x7FU);
        tableBase = 0xB;
        if (changeType == 0xE) {
            gEquipItemId = 3;
            gEquipNo = 0;
            tableBase = 0;
        } else {
            gEquipItemId = 0;
            gEquipNo = 0x80;
        }
        game[0x84C4] = 8;
        for (; idx < 11; idx++) {
            slot = game + idx * 4;
            slot[0x23FC] = slot[0x8854];
            slot[0x23FD] = slot[0x8855];
            slot[0x23FE] = slot[0x8856];
            entryOffset = (tableBase + idx) * 3;
            slot[0x8854] = *(&gPlayerChangeItemTable + entryOffset);
            slot[0x8855] = *(&D_800A93D1 + entryOffset);
            slot[0x8856] = *(&D_800A93D2 + entryOffset);
        }
    } else {
        if (isEventFlagSet(&Common_flg, 0x7FU) != 0) {
            for (; idx < 10; idx++) {
                __repair_phase_ptr = game + idx * 4;
                __repair_phase_ptr[0x8854] = __repair_phase_ptr[0x23FC];
                __repair_phase_ptr[0x8855] = __repair_phase_ptr[0x23FD];
                __repair_phase_ptr[0x8856] = __repair_phase_ptr[0x23FE];
            }
            game[0x84C4] = game[0x23FB];
            savedId = game[0x23FA];
            status[8] = savedId;
            if (savedId != 0x80) {
                status[0xA] = *(game + (game[0x23FA] << 2) + 0x8854);
            } else {
                status[0xA] = 0;
            }
            game[0x887C] = (changeType & 1) ? 0x30 : 0x2F;
            game[0x887D] = 1;
            game[0x887E] = 0;
        }
        clearFlagBit(&Common_flg, 0x7FU);
    }
}
