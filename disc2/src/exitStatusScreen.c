/* identical to exitStatusScreen in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr *)((s8 *)(expr) + (offset)))
#endif

extern u8 gEquipItemNo;
extern u8 gFileEquipItemId;
extern char gStatusWork[];
extern s16 D_800D47A8;
extern char gPlayerWork[];
extern u16 gGameFlagMask[];
extern s32 gGameStatusFlag;
extern char g_itemIdBySlot[];
extern char gItemSlotData[];
extern u16 gPlayerStatusFlg[];
extern s8 gStatusScreenBgFlag;
extern s8 gBgChangeFlag;
extern s16 gViewIndex[];
extern u8 g_savedCutNo;
extern u8 gCurCutId;
extern void *gRoomWork;
extern s32 g_savedRoomLight;

void taskExit(void);
void removeWeaponPartsCount(void *arg0);
void loadStatusScreenBackground(s32 arg0);
s32 bgSetMode(s32 arg0, s32 arg1);
s32 buildPlayerWeaponParts(void *arg0);
s32 taskSignal(s32 arg0, void *arg1);
s32 loadPlayerWeaponModel(void *arg0);
void sndSysArmsSet(u16 arg0);
s32 loadSpriteTimFromCd(void *arg0);
void setGeomOffset(s32 arg0, s32 arg1);
void setGeomScreen(s32 arg0);

/**
 * Leaves the status/inventory screen and hands control back to the game. It saves the current
 * equipment selection, reloads the player's weapon model and parts when the equipped weapon changed
 * (also updating the weapon sound), restores the camera cut number and room light saved when the
 * screen opened, then signals the task and exits.
 */
void exitStatusScreen(void) {
    s32 once_0;
    char *pStatus;
    char *pPlayer;
    u8 old8;
    u8 oldA;
    u16 wepFlags;
    u16 *pWepFlags;
    s16 *pViewIndex;
    s8 var_v0;

    loadStatusScreenBackground(1);
    do { pStatus = gStatusWork; } while (0);
    if ((D_800D47A8 == 0x32) || (D_800D47A8 == 0x4B) || (D_800D47A8 == 0x43)) {
        do { old8 = *(u8 *)(pStatus + 8); } while (0);
        oldA = *(u8 *)(pStatus + 0xA);
        *(u8 *)(pStatus + 0xE03) = 1;
        gEquipItemNo = 0x80;
        gFileEquipItemId = 0;
        *(u8 *)(pStatus + 0xE04) = old8;
        *(u8 *)(pStatus + 0xE05) = oldA;
    }
    if (*(u8 *)(pStatus + 0x10) == 1) {
        pPlayer = gPlayerWork;
        loadSpriteTimFromCd(pPlayer);
        removeWeaponPartsCount(pPlayer);
        loadPlayerWeaponModel(pPlayer);
    }
    if (*(u8 *)(pStatus + 0xB) != *(u8 *)(pStatus + 0xA)) {
        pWepFlags = &gGameFlagMask[0];
        wepFlags = *pWepFlags & 0xF000;
        *pWepFlags = wepFlags;
        if (*(u8 *)(pStatus + 0xA) != 0) {
            *pWepFlags = wepFlags | *(u8 *)(g_itemIdBySlot + (*(u8 *)(pStatus + 8) * 4));
        }
join_0:
        pPlayer = gPlayerWork;
        removeWeaponPartsCount(pPlayer);
        loadPlayerWeaponModel(pPlayer);
        if (gGameStatusFlag & 0x10000) {
            buildPlayerWeaponParts(pPlayer);
        }
        sndSysArmsSet(gGameFlagMask[0]);
    do { once_0 = 0; } while (0); if (once_0) goto join_0;
    }
    if (*(u8 *)(pStatus + 0x10) == 2) { gBgChangeFlag = (s8) (1); } else { gBgChangeFlag = (s8) (2); }
    *(u8 *)(pStatus + 0x10) = 0;
    if (*(u8 *)(gItemSlotData + (*(u8 *)(pStatus + 8) * 4)) != 0) {
        gPlayerStatusFlg[0] |= 1;
    }
    gStatusScreenBgFlag = 2;
    bgSetMode(0, 0);
    setGeomOffset(0xA0, 0x78);
    pViewIndex = &gViewIndex[0];
    setGeomScreen(M2C_FIELD((s8 *)(*pViewIndex << 5) + M2C_FIELD(gRoomWork, s32, 0x24), u16, 2) >> 7);
    *pViewIndex = (s16)g_savedCutNo;
    gCurCutId = g_savedCutNo;
    M2C_FIELD(gRoomWork, s32, 0x2C) = g_savedRoomLight;
    taskSignal(0, gRoomWork);
    taskExit();
}
