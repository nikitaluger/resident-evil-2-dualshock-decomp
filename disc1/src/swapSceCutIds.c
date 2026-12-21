typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char Be_flg;
    unsigned char pad1;
    unsigned char Fcut;
    unsigned char Fcut2;
    unsigned char pad3[0x10];
} VCUT;

typedef struct {
    unsigned char pad[0x28];
    VCUT *pVcut;
} ROOM;

extern ROOM *gCurrentRoom;
extern unsigned char *pCcutNext;

void cutChange(u8 arg0);

/**
 * Swaps two camera-cut IDs in the room's VCUT table and updates the pending next cut.
 *
 * Script args: Data[1] is the source cut ID, Data[2] is the replacement cut ID.
 * If the pending next cut matches the source ID, it is changed immediately.
 * Returns 1 to continue the SCE task.
 */
u32 swapSceCutIds(SCE_TASK *pSce) {
    VCUT *pCcut;
    s32 fromId;
    s32 toId;
    u8 curCut;
    s32 curCut2;

    pCcut = gCurrentRoom->pVcut;
    fromId = pSce->Data[1];
    toId = pSce->Data[2];
    curCut = pCcut->Fcut;
    if ((curCut & 0xFF) != 0xFF) {
        do {
            if ((curCut & 0xFF) == fromId) {
                pCcut->Fcut = toId;
            } else if ((curCut & 0xFF) == toId) {
                pCcut->Fcut = fromId;
            }
            curCut2 = pCcut->Fcut2;
            if (curCut2 == fromId) {
                pCcut->Fcut2 = toId;
            } else if (curCut2 == toId) {
                pCcut->Fcut2 = fromId;
            }
            pCcut++;
            curCut = pCcut->Fcut;
        } while (curCut != 0xFF);
    }
    if (pCcutNext[2] == fromId) {
        cutChange(toId);
    }
    pSce->Data += 3;
    return 1;
}
