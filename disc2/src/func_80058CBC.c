/* identical to func_80058CE4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char pad[0x34];
    unsigned short *pFloor;
} ROOM;

extern ROOM *D_800CE2DC;

int func_80058CBC(SCE_TASK *pSce) {
    unsigned short *A0;
    unsigned int D0;

    A0 = D_800CE2DC->pFloor;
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
