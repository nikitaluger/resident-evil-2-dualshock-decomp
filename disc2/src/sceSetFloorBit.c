/* identical to func_80058CE4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char pad[0x34];
    unsigned short *pFloor;
} ROOM;

extern ROOM *gRoomWork;

/* Sets or clears bit 7 of a floor level word in the room block, chosen by the current floor word in the scene data */ int sceSetFloorBit(SCE_TASK *pTask) {
    unsigned short *pFloorWord;
    unsigned int floorIndex;

    pFloorWord = gRoomWork->pFloor;
    floorIndex = pTask->Data[1];
    if (floorIndex < *pFloorWord) {
        pFloorWord = (unsigned short *) (-(-((unsigned int) pFloorWord + floorIndex * 12) - 12));
        if (pTask->Data[2] == 1) {
            *pFloorWord &= ~0x80;
        } else {
            *pFloorWord |= 0x80;
        }
    }
    pTask->Data += 3;
    return 1;
}
