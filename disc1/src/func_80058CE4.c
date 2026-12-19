typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char pad[0x34];
    unsigned short *pFloor;
} ROOM;

extern ROOM *pRoom;

int func_80058CE4(SCE_TASK *pSce) {
    unsigned short *A0;
    unsigned int D0;

    A0 = pRoom->pFloor;
    D0 = pSce->Data[1];
    if (D0 < *A0) {
        A0 = (unsigned short *) (-(-((unsigned int) A0 + D0 * 12) - 12));
        if (pSce->Data[2] == 1) {
            *A0 &= ~0x80;
        } else {
            *A0 |= 0x80;
        }
    }
    pSce->Data += 3;
    return 1;
}
