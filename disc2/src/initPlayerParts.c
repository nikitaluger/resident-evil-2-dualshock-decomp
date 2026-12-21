/* identical to func_800532D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gPlayerWork[];
extern s32 gStatusFlag;
extern void *gPartsTable;
extern s32 D_800D77F8;
extern s32 D_800D8CA4;
extern s32 D_800D7618;
extern s32 D_800D7810;
extern s32 gWorkAllocPtr;
void func_80041038(u8 *arg0);
s32 copyEnemyPartsWork(u8 *arg0, s32 arg1);
void loadPlayerWeaponModel(u8 *arg0);
s32 func_8002E514(u8 *arg0, s32 arg1);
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
    if ((gStatusFlag & 0x10000) != 0) {
        func_80041038(player);
        parts = (u8 *)gPartsTable;
        t1 = D_800D77F8;
        t2 = D_800D8CA4;
        t3 = D_800D7618;
        t4 = D_800D7810;
        *(s32 *)(parts + 0x76C) = t1;
        *(s32 *)(parts + 0x774) = t2;
        *(s32 *)(parts + 0x770) = t3;
        *(s32 *)(parts + 0x778) = t4;
        gWorkAllocPtr = copyEnemyPartsWork(player, gWorkAllocPtr);
        loadPlayerWeaponModel(player);
        gWorkAllocPtr = func_8002E514(player, gWorkAllocPtr);
        buildPlayerWeaponParts(player);
    }
}
