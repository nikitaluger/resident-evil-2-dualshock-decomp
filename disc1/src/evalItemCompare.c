extern u8 gEquipNo;
extern u8 gItemWork[];

/**
 * Evaluates a 3-byte item-comparison command read from the stream pointer at ctx+0x1C and advances
 * that pointer by 3. itemId is the equipped item's id (gItemWork[gEquipNo], or 0 when gEquipNo has bit
 * 7 set, meaning nothing equipped); the command's second byte selects the comparison (==, >, >=, <,
 * <=, !=, bit-test) against the third byte. Returns the boolean result, or true for an unknown opcode.
 */
s32 evalItemCompare(void *pCtx) {
    u8 *pCmd;
    u8 itemId;
    u8 operand;
    u8 compareOp;

    pCmd = *(u8 **)((u8 *)pCtx + 0x1C);
    itemId = 0;
    if ((gEquipNo & 0x80) == 0) {
        itemId = gItemWork[gEquipNo * 4];
    }
    *(u8 * volatile *)((u8 *)pCtx + 0x1C) = (u8 *)(*(u8 * volatile *)((u8 *)pCtx + 0x1C) + 3);
    compareOp = pCmd[1];
    operand = pCmd[2];
    switch (compareOp) {
    case 0: return operand == itemId;
    case 1: return itemId > operand;
    case 2: return itemId >= operand;
    case 3: return itemId < operand;
    case 4: return itemId <= operand;
    case 5: return operand != itemId;
    case 6: return (operand & itemId) != 0;
    }
    return 1;
}
