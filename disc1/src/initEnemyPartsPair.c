struct PARTS_W {
    s32 Be_flg;
    u8 pad1[0x28];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad2[0x3C];
    u8 *pSuper;
    u8 pad3[0x0E];
    s16 Timer3;
    u8 pad4[0x0C];
    u8 *pOya_parts;
    u8 pad5[0x14];
};

/**
 * Initializes a pair of adjacent PARTS_W nodes for an enemy. The first node is part 0x14 (0x11 when
 * the enemy id at +8 is 14) and the second is the node after it; both are linked to parent part 0xB's
 * work area and given their positions, flags and parent pointers.
 */
void initEnemyPartsPair(u8 *pEnemy) {
    struct PARTS_W *pNode;
    struct PARTS_W *pParts;
    struct PARTS_W *pParent;

    pParts = (struct PARTS_W *)*(s32 *)(pEnemy + 0x198);
    pParent = pParts + 0xB;
    pNode = pParts + 0x14;
    if (pEnemy[8] == 14) {
        pNode = pParts + 0x11;
    }
    pNode->Be_flg = 1;
    pNode->pSuper = (u8 *)&pParent->pad1[0x44];
    pNode->Pos_x = 0x40;
    pNode->Pos_y = 0x3C0;
    pNode->pOya_parts = (u8 *)&pParent->Be_flg;
    pNode->Pos_z = 0;
    pNode->Timer3 = 0xFF;
    pNode++;
    pNode->Pos_x = 0x87;
    pNode->Be_flg = 0;
    pNode->pSuper = (u8 *)&pParent->pad1[0x44];
    pNode->pOya_parts = (u8 *)&pParent->Be_flg;
    pNode->Pos_y = 0x1C3;
    pNode->Pos_z = 0;
}
