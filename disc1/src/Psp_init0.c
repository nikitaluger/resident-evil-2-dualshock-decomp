/* Head of the room work area (ROOM_WORK in Room_set). Byte 7 is the maximum
 * sprite count, which sizes the cut-scene sprite tables. */
typedef struct {
    u8 pad[7];
    u8 nSpriteMax;
} RoomWorkHead;

extern RoomWorkHead *gCurrentRoom;
extern u8 *gRodemBufPtr[];
extern void *gCutSpriteState;

/** First half of the cut-scene sprite setup (see Psp_init1): carves the
 * 4-byte-per-sprite state table out of the room work buffer. gCutSpriteState
 * takes the current free-work block and the free-work cursor advances past
 * nSpriteMax entries. */
void Psp_init0(void) {
    gCutSpriteState = gRodemBufPtr[0];
    gRodemBufPtr[0] = gRodemBufPtr[0] + (u32) gCurrentRoom->nSpriteMax * 4;
}
