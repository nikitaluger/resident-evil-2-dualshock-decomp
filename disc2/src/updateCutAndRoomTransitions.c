/* identical to func_80054930 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ROOM *gRoomWork;
extern unsigned char *g_vcutEntry;

void setupCutAndRoomWork(u8 arg0);

/**
 * Walks the current room's vcut entries, swapping oldId/newId in each entry's
 * Fcut and Fcut2 until a 0xFF terminator, then triggers setupCutAndRoomWork when
 * g_vcutEntry[2] matches oldId; advances the task's data pointer by 3.
 */
u32 updateCutAndRoomTransitions(SCE_TASK *task) {
    VCUT *vcut;
    s32 oldId;
    s32 newId;
    u8 cur;
    s32 next;

    vcut = gRoomWork->pVcut;
    oldId = task->Data[1];
    newId = task->Data[2];
    cur = vcut->Fcut;
    if ((cur & 0xFF) != 0xFF) {
        do {
            if ((cur & 0xFF) == oldId) {
                vcut->Fcut = newId;
            } else if ((cur & 0xFF) == newId) {
                vcut->Fcut = oldId;
            }
            next = vcut->Fcut2;
            if (next == oldId) {
                vcut->Fcut2 = newId;
            } else if (next == newId) {
                vcut->Fcut2 = oldId;
            }
            vcut++;
            cur = vcut->Fcut;
        } while (cur != 0xFF);
    }
    if (g_vcutEntry[2] == oldId) {
        setupCutAndRoomWork(newId);
    }
    task->Data += 3;
    return 1;
}
