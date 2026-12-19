/* identical to func_80053BD4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad0[2];
    s8 Sub_ctr;
    u8 pad1;
    u8 Ifel_ctr[4];
    s8 Loop_ctr[4];
    u8 Loop_if_class[4][4];
    u8 *Data;
    u8 *Lstack[4][4];
    u8 *Lbreak[4][4];
    s16 Lcnt[8][4];
} SCE_TASK;

typedef struct {
    u16 unk0;
    s16 Ofs;
} FOR2;

extern s16 D_800D47A4[];

u32 func_80053BAC(SCE_TASK *pSce) {
    register u32 D0;
    register u32 Sub_ctr;
    register u32 Loop_ctr;
    register u8 *pData;

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    if (D_800D47A4[pData[5]]) {
        Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
        D0 = ((FOR2 *) pData)->Ofs;
        pSce->Lcnt[Sub_ctr][Loop_ctr] = D_800D47A4[pData[5]];
        pSce->Data = pData += 6;
        pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
        pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
        pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    } else {
        D0 = ((FOR2 *) pData)->Ofs;
        pSce->Data = pData + D0 + 6;
    }
    return 1;
}
