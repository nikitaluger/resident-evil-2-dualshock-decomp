/* CD sector address: BCD minute/second/sector plus track (PsyQ CdlLOC). */
typedef struct {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} CdlLOC;

extern s32 StFinalSector;
extern s32 StRingIdx1;
extern s32 StRingIdx2;
extern s32 StRingAddr;
extern CdlLOC StHeaderLoc;
extern s32 StHeaderSize;
extern void (*StFunc1)(void);

/** CD data-ready callback: mark the ring entry just filled by the CD interrupt
 * as ready (status 2), publish its sector position and size for StGetHeader,
 * advance the ring index and hand control to the user's stream callback. */
void cdDataReadyCallback(void) {
    u8 *ringEntry;

    ringEntry = (u8 *)StRingAddr + (StRingIdx2 << 5);
    *(s16 *)ringEntry = 2;
    StHeaderLoc = *(CdlLOC *)(ringEntry + 0x1C);
    StHeaderSize = *(s32 *)(ringEntry + 8);
    StRingIdx2 = StRingIdx1;
    if (StFunc1 != NULL) {
        StFunc1();
    }
    StFinalSector = 0;
}
