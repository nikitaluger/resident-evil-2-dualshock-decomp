extern s32 *gDoor;
s32 buildGt3Packets(u8 *arg0, s32 arg1, s32 arg2);

/**
 * Sets up one door actor's rendering data: points the door work at the TMD model
 * selected by modelId, stores the model's primitive block and the light grey vertex
 * colour, then builds the door's GT3 packets and stores the end of the packet area.
 */
void setupDoorObject(u8 *pDoorWork, u32 modelId) {
    s32 *pDoorData;
    s32 *pModel;

    pDoorData = gDoor;
    pModel = (s32 *)pDoorData[1];
    *(s32 *)(pDoorWork + 0x7C) = 0x808080;
    *(s32 *)(pDoorWork + 0x14) = (s32)(pModel + modelId * 0xE);
    *(s32 *)(pDoorWork + 0x1C) = (s32)(pModel + modelId * 0xE + 7);
    pModel = (s32 *)buildGt3Packets(pDoorWork + 0x10, pDoorData[0], 0);
    ((s32 *)gDoor)[0] = (s32)pModel;
}
