extern s8 gRoomVabId[];
extern void *gCurrentRoom;
extern s32 gRoomVabHeadPtr;
extern s32 gRoomVabHeadPtrAlt;
extern s32 gRoomVabBodyPtr;

s16 SsVabOpenHead(s32, s16, s32);
s32 SsVabClose(s8);
s8 svVabTransfer(s8);

/**
 * Reloads the room's VAB after room data compaction: closes the old VAB, refreshes header/body pointers
 * from the room header, then opens and transfers the VAB until both steps succeed.
 */
void roomLoadVab(void) {
    s32 vabHead;
    s8 vabId;
    s8 vabId2;

    if (gRoomVabId[0] != -1) {
        SsVabClose(gRoomVabId[0]);
        gRoomVabId[0] = -1;
    }
    /*__repair_chain_scope*/do { vabHead = ((s32 *)gCurrentRoom)[2];
    gRoomVabHeadPtr = vabHead; } while (0);
    /*__repair_chain_scope*/do { gRoomVabHeadPtrAlt = vabHead; } while (0);
    gRoomVabBodyPtr = ((s32 *)gCurrentRoom)[3];
    do {
        vabId = SsVabOpenHead(gRoomVabBodyPtr, 2, 0x14440);
        gRoomVabId[0] = vabId;
    } while (vabId == -1);
    do {
        vabId2 = svVabTransfer(gRoomVabId[0]);
        gRoomVabId[0] = vabId2;
    } while (vabId2 == -1);
}
