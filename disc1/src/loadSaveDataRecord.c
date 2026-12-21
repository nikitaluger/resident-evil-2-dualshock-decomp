extern s32 gRodemBufPtr;
extern u8 gSaveSlot;
extern u8 gSaveData[];
extern u8 dieDemoTaskLoop;
void CdRead(s32, u8 *, s32, u8 *);
s32 copyMem16(u8 *, u8 *, s32);

/**
 * Reads CD file 0xA8 into the title overlay's CD staging buffer (0x8018D270) and copies the 0x798-byte
 * save-data record selected by gSaveSlot into the in-RAM save area (gSaveData). Called when a new game
 * starts, so the save data for the chosen scenario begins from its per-slot record.
 */
void loadSaveDataRecord(void) {
    u8 *cdBuf;

    cdBuf = (u8 *)0x8018D270;
    gRodemBufPtr = 0x8011A000;
    CdRead(0xA8, cdBuf, 0, &dieDemoTaskLoop + 0x2C);
    copyMem16(gSaveData, cdBuf + (gSaveSlot * 0x798), 0x798);
}
