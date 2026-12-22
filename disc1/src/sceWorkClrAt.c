extern u8 gPlayerAtNo[];
extern u8 *gCurrentRoom;
extern u8 gRoomObjects[];

/**
 * Clears the 16-bit work word at +0xA of the player header (gPlayerAtNo), of every
 * live enemy, and of every object model in the room. An entry counts as live when
 * bit 0 of its flag word is set; the word is set to 0xFFFF (none). Original
 * source: Sce_work_clr_at. Enemies are walked from pEnemy[2] to ppEnemy_end, the
 * object models up to gCurrentRoom->nOmodel entries of 0x1F8 bytes.
 */
void sceWorkClrAt(void) {
    s8 *pEm;
    s32 **ppEm;
    s8 *pOm;
    s8 *pOmEnd;

    *(u16 *)gPlayerAtNo = 0xFFFF;
    for (ppEm = (s32 **)(gPlayerAtNo + 0x21A); ppEm != *(s32 **)(gPlayerAtNo - 0x18CE); ppEm++) {
        pEm = *(s8 **)ppEm;
        if ((*(s32 *)pEm & 1) != 0) {
            *(u16 *)(pEm + 0xA) = 0xFFFF;
        }
    }
    pOm = gRoomObjects;
    pOmEnd = pOm + *(u8 *)(gCurrentRoom + 2) * 0x1F8;
    for (; pOm < pOmEnd; pOm += 0x1F8) {
        if ((*(s32 *)pOm & 1) != 0) {
            *(u16 *)(pOm + 0xA) = 0xFFFF;
        }
    }
}
