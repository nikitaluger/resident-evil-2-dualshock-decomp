#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr *)((s8 *)(expr) + (offset)))
#endif

extern u8 gEquipNo;
extern u8 gEquipItemId;
extern char gStatus[];
extern s16 gSceWorkVar2;
extern char gPlayerWork[];
extern u16 gEquipWeapon[];
extern s32 gGameStatusFlags;
extern char Inventory[];
extern char gItemWork[];
extern u16 gPlayerStatus[];
extern s8 gMainVloop;
extern s8 gBgChangeFlag;
extern s16 gCutNo[];
extern u8 gPendingCutNo;
extern u8 gNextCutNo;
extern void *gCurrentRoom;
extern s32 gSavedRoomLight;

void releaseCdAsyncSlot(void);
void removeWeaponPartsCount(void *arg0);
void statusLoadScreenImage(s32 arg0);
s32 bgSetMode(s32 arg0, s32 arg1);
s32 setupEnemyPartsModel(void *arg0);
s32 clearCdAsyncSlotFlag(s32 arg0, void *arg1);
s32 Pl_weapon_chg(void *arg0);
void sndSysArmsSet(u16 arg0);
s32 loadPlayerPldModel(void *arg0);
void setGeomOffset(s32 arg0, s32 arg1);
void setGeomScreen(s32 arg0);

/**
 * Closes the status/inventory screen and returns to gameplay. It restores the saved weapon state,
 * refreshes the player's weapon model, resets the background mode, geometry screen and cut number from
 * the room data, and restarts the main loop.
 */
void statusScreenClose(void) {
    s32 loopOnce;
    char *pStatus;
    char *pPlayer;
    u8 oldWeapon;
    u8 oldWeapon2;
    u16 wepFlags;
    u16 *pWeapon;
    s16 *pCutNo;
    s8 var_v0;

    statusLoadScreenImage(1);
    do { pStatus = gStatus; } while (0);
    if ((gSceWorkVar2 == 0x32) || (gSceWorkVar2 == 0x4B) || (gSceWorkVar2 == 0x43)) {
        do { oldWeapon = *(u8 *)(pStatus + 8); } while (0);
        oldWeapon2 = *(u8 *)(pStatus + 0xA);
        *(u8 *)(pStatus + 0xE03) = 1;
        gEquipNo = 0x80;
        gEquipItemId = 0;
        *(u8 *)(pStatus + 0xE04) = oldWeapon;
        *(u8 *)(pStatus + 0xE05) = oldWeapon2;
    }
    if (*(u8 *)(pStatus + 0x10) == 1) {
        pPlayer = gPlayerWork;
        loadPlayerPldModel(pPlayer);
        removeWeaponPartsCount(pPlayer);
        Pl_weapon_chg(pPlayer);
    }
    if (*(u8 *)(pStatus + 0xB) != *(u8 *)(pStatus + 0xA)) {
        pWeapon = &gEquipWeapon[0];
        wepFlags = *pWeapon & 0xF000;
        *pWeapon = wepFlags;
        if (*(u8 *)(pStatus + 0xA) != 0) {
            *pWeapon = wepFlags | *(u8 *)(Inventory + (*(u8 *)(pStatus + 8) * 4));
        }
join_0:
        pPlayer = gPlayerWork;
        removeWeaponPartsCount(pPlayer);
        Pl_weapon_chg(pPlayer);
        if (gGameStatusFlags & 0x10000) {
            setupEnemyPartsModel(pPlayer);
        }
        sndSysArmsSet(gEquipWeapon[0]);
    do { loopOnce = 0; } while (0); if (loopOnce) goto join_0;
    }
    if (*(u8 *)(pStatus + 0x10) == 2) { gBgChangeFlag = (s8) (1); } else { gBgChangeFlag = (s8) (2); }
    *(u8 *)(pStatus + 0x10) = 0;
    if (*(u8 *)(gItemWork + (*(u8 *)(pStatus + 8) * 4)) != 0) {
        gPlayerStatus[0] |= 1;
    }
    gMainVloop = 2;
    bgSetMode(0, 0);
    setGeomOffset(0xA0, 0x78);
    pCutNo = &gCutNo[0];
    setGeomScreen(M2C_FIELD((s8 *)(*pCutNo << 5) + M2C_FIELD(gCurrentRoom, s32, 0x24), u16, 2) >> 7);
    *pCutNo = (s16)gPendingCutNo;
    gNextCutNo = gPendingCutNo;
    M2C_FIELD(gCurrentRoom, s32, 0x2C) = gSavedRoomLight;
    clearCdAsyncSlotFlag(0, gCurrentRoom);
    releaseCdAsyncSlot();
}
