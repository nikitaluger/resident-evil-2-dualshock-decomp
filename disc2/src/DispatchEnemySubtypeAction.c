/* identical to func_8003FEE4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_8003F600 (matched), with its names changed by decompdecomp */
typedef void (*EnemyActionHandler)(void *, s32, s32);

extern s32 gGameStatusFlag[];
extern EnemyActionHandler gEnemySubtypeActionHandlers[];

/**
 * Sets the global active-entity flag and dispatches to the enemy subtype
 * action handler selected by the entity's subtype field.
 */
void DispatchEnemySubtypeAction(void *entity) {
    gGameStatusFlag[0] |= 0x40;
    gEnemySubtypeActionHandlers[((u8 *)entity)[5]](entity, *(s32 *)((u8 *)entity + 0x108), *(s32 *)((u8 *)entity + 0x17C));
}
