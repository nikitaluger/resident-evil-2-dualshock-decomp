/* identical to func_80040C48 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern u8 D_800A6D37[];

/**
 * Initializes an enemy parts-work node for the entity's current state, links the child part to its
 * parent, and sets its default local position and flags. For part kind 2 it also updates a global flag
 * byte.
 */
void initEnemyPartsNode(u8 *entity) {
    struct PARTS_W *parentPart;
    struct PARTS_W *childPart;

    parentPart = (struct PARTS_W *)*(s32 *)(entity + 0x198) + 0xB;
    childPart = parentPart + 5;
    if (((entity[8] & 1) != 0) && (entity[8] < 10)) {
        childPart = parentPart + 9;
    }
    if (entity[8] == 14) {
        childPart++;
    }
    childPart->pSuper = (u8 *)&parentPart->pad1[0x44];
    childPart->Be_flg = 0;
    childPart->pOya_parts = (u8 *)&parentPart->Be_flg;
    childPart->Pos_x = 0;
    childPart->Pos_y = 0x96;
    childPart->Pos_z = 0;
    if ((*(u16 *)(entity + 0x10E) & 0xFFF) == 2) {
        D_800A6D37[0] |= 0x80;
        if ((entity[8] == 8) || (entity[8] == 10)) {
            D_800A6D37[0] = 3;
        }
    }
}
