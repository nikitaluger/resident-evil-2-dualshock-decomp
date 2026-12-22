s32 isEventFlagSet(s32 arg0, u32 arg1);
void setItemWorkNum(u32 no, u32 num);
extern u8 gEventFlags[];
extern u8 gItemWork[];
extern u8 gEquipNo;
extern u8 gStatusBlinkTimer;
extern u16 gMachinegunTrg[];

/** Consumes rounds of the equipped item when it is used: machinegun-type
 *  ids (0xF/0x12 via gStatusBlinkTimer+4, 0x10 via gMachinegunTrg) are rate-limited by
 *  the trigger counter, then the item-work count is decremented and written
 *  back. Id 0xE consumes two rounds when flag is set. Returns 1 while the item
 *  still has rounds (or is event-flagged/infinite), 0 when it is exhausted. */
s32 Tama_decrease_i(u32 itemId, s32 flag)
{
    u32 itemNo;
    u32 num;

    itemNo = gEquipNo;
    num = *(gItemWork + (itemNo * 4));
    if (isEventFlagSet((s32)&gEventFlags, itemId) != 0) {
        return 1;
    }
    if (num == 0xFF) {
        return 1;
    }
    if ((itemId == 0xF) || (itemId == 0x12)) {
        (*(u16 *)((u8 *)&gStatusBlinkTimer + 4))++;
        if ((s16)(*(u16 *)((u8 *)&gStatusBlinkTimer + 4)) < 8) {
            return 1;
        }
        *(u16 *)((u8 *)&gStatusBlinkTimer + 4) = 0;
        if (num == 0) {
            return 0;
        }
        num--;
        setItemWorkNum(itemNo, num);
    }
    if (itemId == 0x10) {
        u16 *pTrg = gMachinegunTrg;
        u16 nextTrg = *pTrg + 1;
        *pTrg = nextTrg;
        if ((s16)nextTrg < 8) {
            return 1;
        }
        *pTrg = 0;
        if (num == 0) {
            return 0;
        }
        num--;
        setItemWorkNum(itemNo, num);
    }
    if (itemId == 0xE) {
        if (flag != 0) {
            num -= 2;
        } else {
            num--;
        }
        setItemWorkNum(itemNo, num);
        return 1;
    }
    if (num != 0) {
        setItemWorkNum(itemNo, num - 1);
        return 1;
    }
    return 0;
}
