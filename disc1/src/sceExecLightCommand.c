extern RoomLightTableView *gCurrentRoom;

/**
 * Executes a 6-byte light scene command: it writes the command's 16-bit value
 * into one range component (axis pData[3]) of the room light selected by
 * pData[2], then advances the command stream by 6 bytes. Always returns 1.
 */
int sceExecLightCommand(SceCmdStream *pSce) {
    u8 *pData;

    pData = pSce->Data;
    gCurrentRoom->pLight[pData[2]].Range[pData[3]] = *(u16 *) (pData + 4);
    pSce->Data = pData + 6;
    return 1;
}
