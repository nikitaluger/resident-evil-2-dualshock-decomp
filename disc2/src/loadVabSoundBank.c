/* identical to func_80034A84 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void releaseVabSlot(s16 arg0);
s16 ssVabOpenHeadSticky(s32 arg0, s16 arg1, s32 arg2);
s16 ssVabTransBody(s32 arg0, s16 arg1);
s16 ssVabTransCompleted(s16 arg0);
extern s8 gVabId[];
extern s32 gVabHeadTable;
extern s32 gEdtTable;
extern s32 gVabHeadOffset;

/** Copies VAB sound bank data into a work buffer, opens the VAB head sticky (retrying until
 * successful), transfers its body, and marks the transfer complete. */
void loadVabSoundBank(void) {
    s8 openResult;
    s8 *vabIdPtr;
    typedef struct Rec { s32 w[4]; } Rec;
    typedef struct Rec8 { u8 b[8]; } Rec8;
    Rec *dst;
    Rec *src;
    Rec *copyEnd;

    dst = (Rec *)0x801FB700;
    src = (Rec *)0x80192A20;
    do {
        copyEnd = (Rec *)0x80193650;
    } while (0);
    do {
        *dst = *src;
        src++;
        dst++;
    } while (src != copyEnd);
    *(Rec8 *)dst = *(Rec8 *)src;
    vabIdPtr = gVabId;
    gVabHeadTable = gVabHeadOffset + 0x801FB700;
    if (*vabIdPtr >= 0) {
        releaseVabSlot(*vabIdPtr);
        *vabIdPtr = -1;
    }
    gEdtTable = 0x801FB700;
    do {
        openResult = ssVabOpenHeadSticky(gVabHeadTable, 0, 0x3DC50);
        gVabId[0] = openResult;
    } while (openResult == -1);
    ssVabTransBody(0x80193658, gVabId[0]);
    ssVabTransCompleted(1);
}
