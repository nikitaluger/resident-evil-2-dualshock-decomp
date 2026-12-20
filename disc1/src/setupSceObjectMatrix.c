extern u8 gIdentityMatrix[];
extern u8 gGame[];
extern u8 *D_800CFD90;

/**
 * Sets up one SCE object from a 16-byte record: chooses the object's matrix pointer from the record
 * type (identity, parts work, actor model or effect matrix), copies the record's position and rotation
 * into the object work, and advances the record pointer.
 */
s32 setupSceObjectMatrix(u8 *pSce) {
    u8 *pData;
    u8 *pObj;
    u8 *pGame;
    u8 *pMatrix;
    u32 type;
    u32 index;
    s32 x;
    s32 y;
    s32 z;

    pGame = gGame;
    pData = *(u8 **)(pSce + 0x1C);
    pObj = *(u8 **)(pSce + 0x154);
    type = pData[2];
    index = pData[3];

    switch (type & 0xC0) {
    case 0x00:
        *(u8 **)(pObj + 0x80) = gIdentityMatrix;
        break;
    case 0x40:
        if (index & 0x80) {
            pMatrix = D_800CFD90 + (index & 0x7F) * 0xAC + 0x48;
        } else {
            pMatrix = pGame + 0x3A34;
        }
        *(u8 **)(pObj + 0x80) = pMatrix;
        break;
    case 0x80:
        if (index & 0x80) {
            *(u8 **)(pObj + 0x80) = (u8 *)(*(s32 *)(*(s32 *)(pGame + type * 4 + 0x3A2C) + 0x198) + (index & 0x7F) * 0xAC + 0x48);
        } else {
            *(u8 **)(pObj + 0x80) = (u8 *)(*(s32 *)(pGame + type * 4 + 0x3A2C) + 0x24);
        }
        break;
    case 0xC0:
        *(u8 **)(pObj + 0x80) = (u8 *)(pGame + (type * 0x1F8 + 0xFFFEC73C)) + 0x54;
        break;
    }
    x = *(s16 *)(pData + 4);
    y = *(s16 *)(pData + 6);
    z = *(s16 *)(pData + 8);
    *(s32 *)(pObj + 0x38) = x;
    *(s32 *)(pObj + 0x3C) = y;
    *(s32 *)(pObj + 0x40) = z;
    x = *(s16 *)(pData + 0xA);
    y = *(s16 *)(pData + 0xC);
    z = *(s16 *)(pData + 0xE);
    *(s16 *)(pObj + 0x74) = x;
    *(s16 *)(pObj + 0x76) = y;
    *(s16 *)(pObj + 0x78) = z;
    *(u8 **)(pSce + 0x1C) = pData + 0x10;
    return 1;
}
