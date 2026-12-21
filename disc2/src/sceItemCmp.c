/* identical to func_80058528 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gEquipItemNo;
extern u8 gItemSlotData[];

/**
 * Script command that compares the currently equipped item's ID against an immediate value using the
 * requested comparison operator. Advances the script pointer by 3 bytes and returns whether the
 * comparison succeeds.
 */
s32 sceItemCmp(void *scriptCtx) {
    u8 *cmd;
    u8 equippedItemId;
    u8 value;
    u8 op;

    cmd = *(u8 **)((u8 *)scriptCtx + 0x1C);
    equippedItemId = 0;
    if ((gEquipItemNo & 0x80) == 0) {
        equippedItemId = gItemSlotData[gEquipItemNo * 4];
    }
    *(u8 * volatile *)((u8 *)scriptCtx + 0x1C) = (u8 *)(*(u8 * volatile *)((u8 *)scriptCtx + 0x1C) + 3);
    op = cmd[1];
    value = cmd[2];
    switch (op) {
    case 0: return value == equippedItemId;
    case 1: return equippedItemId > value;
    case 2: return equippedItemId >= value;
    case 3: return equippedItemId < value;
    case 4: return equippedItemId <= value;
    case 5: return value != equippedItemId;
    case 6: return (value & equippedItemId) != 0;
    }
    return 1;
}
