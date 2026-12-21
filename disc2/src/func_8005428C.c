/* identical to func_800542B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern unsigned short gSceWorkVar[];

int func_8005428C(SCE_TASK *pSce) {
    unsigned int Dst_ofs;
    unsigned char *pData;
    unsigned char D0;
    unsigned char D2;

    pData = pSce->Data;
    D0 = pData[1];
    Dst_ofs = pData[2];
    D2 = pData[3];
    pData += 4;
    pSce->Data = pData;
    if (D2 != 0) {
        *(short *) (pData + Dst_ofs) = gSceWorkVar[D0];
    } else {
        pData[Dst_ofs] = (unsigned char) gSceWorkVar[D0];
    }
    return 1;
}
