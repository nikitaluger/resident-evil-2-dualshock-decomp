#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr *)((s8 *)(expr) + (offset)))
#endif

extern u8 D_800D5BF8;
extern u8 D_800D5BFA;
extern char gStatus[];
extern s16 D_800D47F0;
extern char gPlayerWork[];
extern u16 D_800CFD06[];
extern s32 gStatusFlags;
extern char Inventory[];
extern char D_800D4A3D[];
extern u16 D_800CFD4C[];
extern s8 gMainVloop;
extern s8 D_800DFC1B;
extern s16 gCutNo[];
extern u8 D_800D4E00;
extern u8 D_800CFBF2;
extern void *pRoom;
extern s32 D_800DCBCC;

void func_80031FE4(void);
void func_80041060(void *arg0);
void statusLoadScreenImage(s32 arg0);
s32 bgSetMode(s32 arg0, s32 arg1);
s32 setupEnemyPartsModel(void *arg0);
s32 func_8003210C(s32 arg0, void *arg1);
s32 Pl_weapon_chg(void *arg0);
void sndSysArmsSet(u16 arg0);
s32 func_80069210(void *arg0);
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
    if ((D_800D47F0 == 0x32) || (D_800D47F0 == 0x4B) || (D_800D47F0 == 0x43)) {
        do { oldWeapon = *(u8 *)(pStatus + 8); } while (0);
        oldWeapon2 = *(u8 *)(pStatus + 0xA);
        *(u8 *)(pStatus + 0xE03) = 1;
        D_800D5BF8 = 0x80;
        D_800D5BFA = 0;
        *(u8 *)(pStatus + 0xE04) = oldWeapon;
        *(u8 *)(pStatus + 0xE05) = oldWeapon2;
    }
    if (*(u8 *)(pStatus + 0x10) == 1) {
        pPlayer = gPlayerWork;
        func_80069210(pPlayer);
        func_80041060(pPlayer);
        Pl_weapon_chg(pPlayer);
    }
    if (*(u8 *)(pStatus + 0xB) != *(u8 *)(pStatus + 0xA)) {
        pWeapon = &D_800CFD06[0];
        wepFlags = *pWeapon & 0xF000;
        *pWeapon = wepFlags;
        if (*(u8 *)(pStatus + 0xA) != 0) {
            *pWeapon = wepFlags | *(u8 *)(Inventory + (*(u8 *)(pStatus + 8) * 4));
        }
join_0:
        pPlayer = gPlayerWork;
        func_80041060(pPlayer);
        Pl_weapon_chg(pPlayer);
        if (gStatusFlags & 0x10000) {
            setupEnemyPartsModel(pPlayer);
        }
        sndSysArmsSet(D_800CFD06[0]);
    do { loopOnce = 0; } while (0); if (loopOnce) goto join_0;
    }
    if (*(u8 *)(pStatus + 0x10) == 2) { D_800DFC1B = (s8) (1); } else { D_800DFC1B = (s8) (2); }
    *(u8 *)(pStatus + 0x10) = 0;
    if (*(u8 *)(D_800D4A3D + (*(u8 *)(pStatus + 8) * 4)) != 0) {
        D_800CFD4C[0] |= 1;
    }
    gMainVloop = 2;
    bgSetMode(0, 0);
    setGeomOffset(0xA0, 0x78);
    pCutNo = &gCutNo[0];
    setGeomScreen(M2C_FIELD((s8 *)(*pCutNo << 5) + M2C_FIELD(pRoom, s32, 0x24), u16, 2) >> 7);
    *pCutNo = (s16)D_800D4E00;
    D_800CFBF2 = D_800D4E00;
    M2C_FIELD(pRoom, s32, 0x2C) = D_800DCBCC;
    func_8003210C(0, pRoom);
    func_80031FE4();
}
