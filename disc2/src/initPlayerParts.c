/* identical to func_800532D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gPlayerWork[];
extern s32 gGameStatusFlag;
extern void *gPartsTable;
extern s32 gPlTmdPtr;
extern s32 gPlTmd2Ptr;
extern s32 gPlPacPtr;
extern s32 gPlPac2Ptr;
extern s32 gWorkAllocPtr;
void removeWeaponPartsCount(u8 *arg0);
s32 copyEnemyPartsWork(u8 *arg0, s32 arg1);
void loadPlayerWeaponModel(u8 *arg0);
s32 initPlayerWeaponWork(u8 *arg0, s32 arg1);
void buildPlayerWeaponParts(u8 *arg0);

/**
 * Initializes the player's parts and weapon model during room setup when the status flag enables it.
 * Copies saved work values into the parts table, then rebuilds player parts and weapon data.
 */
void initPlayerParts(void) {
    u8 *player;
    u8 *parts;
    s32 t1;
    s32 t2;
    s32 t3;
    s32 t4;

    player = gPlayerWork;
    if ((gGameStatusFlag & 0x10000) != 0) {
        removeWeaponPartsCount(player);
        parts = (u8 *)gPartsTable;
        t1 = gPlTmdPtr;
        t2 = gPlTmd2Ptr;
        t3 = gPlPacPtr;
        t4 = gPlPac2Ptr;
        *(s32 *)(parts + 0x76C) = t1;
        *(s32 *)(parts + 0x774) = t2;
        *(s32 *)(parts + 0x770) = t3;
        *(s32 *)(parts + 0x778) = t4;
        gWorkAllocPtr = copyEnemyPartsWork(player, gWorkAllocPtr);
        loadPlayerWeaponModel(player);
        gWorkAllocPtr = initPlayerWeaponWork(player, gWorkAllocPtr);
        buildPlayerWeaponParts(player);
    }
}
