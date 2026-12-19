void func_8003A92C(void);
void addPrimToList(void *arg0, void *arg1);
extern u8 gCbufId[];
extern s32 *gRodemWorkBuf;

typedef struct { u8 pad[0x1a80]; struct { u8 b[0x1c70]; } r[1]; } func_8003A794_view1;
void flushRodemText(u32 nPacket) {
    s8 *pCom;
    u8 *pSp;
    s32 *pPkt;
    s8 *pEnd;

    pCom = (s8 *)gRodemWorkBuf;
    pPkt = &(((func_8003A794_view1 *) pCom)->r[gCbufId[0]]);
    pSp = pCom + 0x300;
    pEnd = pSp + nPacket * 0x10;

    do {
        if (pSp[0xF] != 0) {
            pPkt[0] = 0x04000000;
            pPkt[1] = ((s32)pSp[0xD] << 24) + 0x64000000 + (u8)pSp[0xE] + ((s32)pSp[0xE] << 8) + ((s32)pSp[0xE] << 16);
            pPkt[2] = *(s32 *)pSp;
            pPkt[4] = *(s32 *)(pSp + 4);
            pPkt[3] = *(s32 *)(pSp + 8);
            addPrimToList((void *)((gCbufId[0] << 12) + (s32)(&gCbufId[0] - 0x23B4) + pSp[0xC] * 4), pPkt);
            pPkt += 5;
        }
        pSp += 0x10;
    } while (pSp < pEnd);

    func_8003A92C();
}
