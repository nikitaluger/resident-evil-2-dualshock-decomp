extern u8 *pEnemy[];
extern u8 gRoomObjects[];
extern u8 *gDoorWork[];

/**
 * Handles the scene command that selects the SCE object used by the parameter commands that follow:
 * kind 1-3 take an enemy work slot, 4 a room object and 5 a door. It clears six words of the scene
 * work area, advances the command pointer past the 3-byte command and returns 1.
 */
u32 selectSceObject(u8 *pSce) {
    u8 kind;
    u8 *pCmd;
    s32 index;

    pCmd = *(u8 **)(pSce + 0x1C);
    *(u32 *)(pSce + 0x158) = 0;
    *(u32 *)(pSce + 0x15C) = 0;
    *(u32 *)(pSce + 0x160) = 0;
    *(u32 *)(pSce + 0x164) = 0;
    *(u32 *)(pSce + 0x168) = 0;
    *(u32 *)(pSce + 0x16C) = 0;
    kind = pCmd[1];
    index = *(s8 *)(pCmd + 2);
    *(u8 **)(pSce + 0x1C) = pCmd + 3;
    switch (kind) {
    case 1:
        *(u8 **)(pSce + 0x154) = pEnemy[0];
        break;
    case 2:
        *(u8 **)(pSce + 0x154) = pEnemy[1];
        break;
    case 3:
        *(u8 **)(pSce + 0x154) = pEnemy[index + 2];
        break;
    case 4:
        *(u8 **)(pSce + 0x154) = gRoomObjects + index * 0x1F8;
        break;
    case 5:
        *(u8 **)(pSce + 0x154) = gDoorWork[index];
        break;
    }
    return 1;
}
