/* identical to func_8003A794 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8003A948(void);
void func_8008F8D0(void *arg0, void *arg1);
extern u8 D_800CE598[];
extern s32 *D_800EA1F4;

typedef struct { u8 pad[0x1a80]; struct { u8 b[0x1c70]; } r[1]; } func_8003A794_view1;
void func_8003A7B0(u32 nPacket) {
    s8 *pCom;
    u8 *pSp;
    s32 *pPkt;
    s8 *pEnd;

    pCom = (s8 *)D_800EA1F4;
    pPkt = &(((func_8003A794_view1 *) pCom)->r[D_800CE598[0]]);
    pSp = pCom + 0x300;
    pEnd = pSp + nPacket * 0x10;

    do {
        if (pSp[0xF] != 0) {
            pPkt[0] = 0x04000000;
            pPkt[1] = ((s32)pSp[0xD] << 24) + 0x64000000 + (u8)pSp[0xE] + ((s32)pSp[0xE] << 8) + ((s32)pSp[0xE] << 16);
            pPkt[2] = *(s32 *)pSp;
            pPkt[4] = *(s32 *)(pSp + 4);
            pPkt[3] = *(s32 *)(pSp + 8);
            func_8008F8D0((void *)((D_800CE598[0] << 12) + (s32)(&D_800CE598[0] - 0x23B4) + pSp[0xC] * 4), pPkt);
            pPkt += 5;
        }
        pSp += 0x10;
    } while (pSp < pEnd);

    func_8003A948();
}
