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
extern u8 gEnemyPartsFlagBuf[];

/**
 * Selects one of an enemy's PARTS_W nodes from the part array at pEm+0x198 (based on its id and
 * routine byte) and initializes it: clears Be_flg, links it to its parent part and places it at the
 * enemy origin with y=0x96. When the enemy type is 2 it also raises bit 0x80 of the global parts flag
 * byte and forces that byte to 3 for ids 8 and 10.
 */
void initEnemyPartsNode(u8 *pEm) {
    struct PARTS_W *pParts;
    struct PARTS_W *pNode;

    pParts = (struct PARTS_W *)*(s32 *)(pEm + 0x198) + 0xB;
    pNode = pParts + 5;
    if (((pEm[8] & 1) != 0) && (pEm[8] < 10)) {
        pNode = pParts + 9;
    }
    if (pEm[8] == 14) {
        pNode++;
    }
    pNode->pSuper = (u8 *)&pParts->pad1[0x44];
    pNode->Be_flg = 0;
    pNode->pOya_parts = (u8 *)&pParts->Be_flg;
    pNode->Pos_x = 0;
    pNode->Pos_y = 0x96;
    pNode->Pos_z = 0;
    if ((*(u16 *)(pEm + 0x10E) & 0xFFF) == 2) {
        gEnemyPartsFlagBuf[0] |= 0x80;
        if ((pEm[8] == 8) || (pEm[8] == 10)) {
            gEnemyPartsFlagBuf[0] = 3;
        }
    }
}
