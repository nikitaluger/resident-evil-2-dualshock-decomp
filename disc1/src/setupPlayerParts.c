extern u8 gPlayerWork[];
extern s32 gGameStatusFlags;
extern void *pPartsWork;
extern s32 gAltPartsTmd;
extern s32 gAltPartsTmd2;
extern s32 gAltPartsPacket;
extern s32 gAltPartsPacket2;
extern s32 gRodemBufPtr;
void removeWeaponPartsCount(u8 *arg0);
s32 setupPartsWork(u8 *arg0, s32 arg1);
void Pl_weapon_chg(u8 *arg0);
s32 setupPartsBuffers(u8 *arg0, s32 arg1);
void setupEnemyPartsModel(u8 *arg0);

/**
 * Player parts setup run from the scheduler. When the player model flag (0x10000) is set it refreshes
 * the player's part data, installs the alternate TMD and packet pointers into the parts work block,
 * rebuilds the per-part work, switches the equipped weapon and reloads the parts model. gRodemBufPtr
 * tracks the next free buffer and is advanced by each setup step.
 */
void setupPlayerParts(void) {
    u8 *pPlayer;
    u8 *pParts;
    s32 tmdPtr;
    s32 tmdPtr2;
    s32 packetPtr;
    s32 packetPtr2;

    pPlayer = gPlayerWork;
    if ((gGameStatusFlags & 0x10000) != 0) {
        removeWeaponPartsCount(pPlayer);
        pParts = (u8 *)pPartsWork;
        tmdPtr = gAltPartsTmd;
        tmdPtr2 = gAltPartsTmd2;
        packetPtr = gAltPartsPacket;
        packetPtr2 = gAltPartsPacket2;
        *(s32 *)(pParts + 0x76C) = tmdPtr;
        *(s32 *)(pParts + 0x774) = tmdPtr2;
        *(s32 *)(pParts + 0x770) = packetPtr;
        *(s32 *)(pParts + 0x778) = packetPtr2;
        gRodemBufPtr = setupPartsWork(pPlayer, gRodemBufPtr);
        Pl_weapon_chg(pPlayer);
        gRodemBufPtr = setupPartsBuffers(pPlayer, gRodemBufPtr);
        setupEnemyPartsModel(pPlayer);
    }
}
