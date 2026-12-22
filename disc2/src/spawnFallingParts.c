/* identical to func_80040CF4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/* Creates two falling part nodes under the enemy's parts list: a falling egg/shell above the enemy at (0x40, 0x3C0, 0) with a 0xFF timer, and a second at (0x87, 0x1C3, 0); the second part is enabled when the enemy is type 14. */ void spawnFallingParts(u8 *enemy) {
    struct PARTS_W *part;
    struct PARTS_W *partsRoot;
    struct PARTS_W *partsOrigin;

    partsRoot = (struct PARTS_W *)*(s32 *)(enemy + 0x198);
    partsOrigin = partsRoot + 0xB;
    part = partsRoot + 0x14;
    if (enemy[8] == 14) {
        part = partsRoot + 0x11;
    }
    part->Be_flg = 1;
    part->pSuper = (u8 *)&partsOrigin->pad1[0x44];
    part->Pos_x = 0x40;
    part->Pos_y = 0x3C0;
    part->pOya_parts = (u8 *)&partsOrigin->Be_flg;
    part->Pos_z = 0;
    part->Timer3 = 0xFF;
    part++;
    part->Pos_x = 0x87;
    part->Be_flg = 0;
    part->pSuper = (u8 *)&partsOrigin->pad1[0x44];
    part->pOya_parts = (u8 *)&partsOrigin->Be_flg;
    part->Pos_y = 0x1C3;
    part->Pos_z = 0;
}
