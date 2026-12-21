/* identical to func_80028A24 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void RotMatrix(s32, s32 *);
void scaleMatrix(s32 *, s32 *);
void transformAndDrawEnemyPart(s32 *, s32 *, s32, s32 *);

/**
 * Builds an enemy's model matrix and draws each active model part.
 * Applies a uniform scale when the enemy scale flag is set, then transforms/draws each part in the part list.
 */
void drawEnemyParts(u8 *enemy) {
    s32 scale[3];
    u8 partCount;
    s32 *part;

    part = *(s32 **)(enemy + 0x198);
    RotMatrix((s32)(enemy + 0x74), (s32 *)(enemy + 0x24));
    if (*(s32 *)enemy & 0x800) {
        scale[0] = *(s16 *)(enemy + 0x176);
        scale[1] = *(s16 *)(enemy + 0x176);
        scale[2] = *(s16 *)(enemy + 0x176);
        scaleMatrix((s32 *)(enemy + 0x24), scale);
    }
    partCount = *(u8 *)(enemy + 0x107);
    do {
        transformAndDrawEnemyPart((s32 *)enemy, part, *part, part + 0x12);
        part += 0x2B;
    } while (--partCount);
}
