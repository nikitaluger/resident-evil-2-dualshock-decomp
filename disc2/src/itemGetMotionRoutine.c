/* identical to func_8003E1DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 itemGetMotionStateTable[]; /* jump table */
extern s32 gGameStatusFlag[];
extern s32 gSysFlags;
extern s8 gDoorDemoType;
extern s8 gDoorDemoFlag;
extern s32 gSavedSystemFlags;

s32 advanceAnimationFrame(u8 *, s32, s32, s32);

/**
 * Runs the item-get animation for an entity: it starts the first animation, and once that finishes it
 * flags the demo, saves the system flags and plays the second animation. At the end it marks the
 * entity done and clears the status bits that lock input.
 */
void itemGetMotionRoutine(u8 *entity, s32 kan, s32 seq) {
    switch (entity[6]) {
    case 0:
        *(s32 *)(entity + 0x14C) = 0x70006;
        entity[6] = 1;
        *(s32 *)(entity + 0x144) = 0;
        gGameStatusFlag[0] |= 0xC0;
        /* fallthrough */
    case 1:
        entity[6] += advanceAnimationFrame(entity, kan, seq, 0x200);
        break;
    case 2:
        gDoorDemoType = 2;
        gDoorDemoFlag = 1;
        gGameStatusFlag[0] |= 0x8000;
        gSavedSystemFlags = gSysFlags;
        entity[6] = 3;
        break;
    case 3:
        break;
    case 4:
        *(s32 *)(entity + 0x14C) = 0x70006;
        entity[6] = 5;
        /* fallthrough */
    case 5:
        entity[6] += advanceAnimationFrame(entity, kan, seq, 0x10200);
        break;
    case 6:
        *(s32 *)(entity + 4) = 1;
        gGameStatusFlag[0] &= ~0x80;
        gGameStatusFlag[0] &= ~0x40;
        break;
    }
}
