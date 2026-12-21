extern u8 *volatile gPlayerEm;

/**
 * AOT trigger handler that shifts the player by a 3-component signed offset taken from the trigger
 * payload: X/Y/Z are added to the player's world position and the 0x20000 bit is set in the player's
 * Be_flg. Always returns 0.
 */
u32 sceAotOffsetPlayerPos(void *pAotData) {
    u8 *pPlayer;
    s16 *pOffset;

    pOffset = (s16 *)pAotData;
    pPlayer = gPlayerEm;
    *(s32 *)(pPlayer + 0x38) += pOffset[0];
    *(s32 *)(pPlayer + 0x3C) += pOffset[1];
    *(s32 *)(pPlayer + 0x40) += pOffset[2];
    *(s32 *)(gPlayerEm + 0) |= 0x20000;
    return 0;
}
