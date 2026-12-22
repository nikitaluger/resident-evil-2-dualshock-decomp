/* identical to func_8005E8F0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct PartsEntry {
    s32 beFlag;     /* 0x00: active flag; cleared on the retired part */
    s32 attribute;  /* 0x04: bit 1 is cleared when the part takes over */
    s32 pTmd;       /* 0x08: mesh TMD pointer */
    s32 pPacket;    /* 0x0C: mesh packet pointer */
    s32 pTmd2;      /* 0x10: second mesh TMD pointer */
    s32 pPacket2;   /* 0x14: second mesh packet pointer */
    u8 pad_18[0x58];
    s32 rgb;        /* 0x70: part colour, 0xRRGGBB */
    u8 pad_74[0x10];
    s16 swapPhase;  /* 0x84: 0 = idle, 1 = swapping, 2 = done */
} PartsEntry;

typedef struct PartsWork {
    u8 pad_00[0x10E];
    u16 flags;        /* 0x10E: 0x100 = parts swap requested */
    u8 pad_110[0x88];
    PartsEntry *parts; /* 0x198: part array */
} PartsWork;

extern u8 gPartsSwapPairs[]; /* seven part indices: the old part of each pair */
extern u8 gPartsSwapNew[]; /* gPartsSwapPairs + 1: the new part of each pair */

/**
 * Completes a parts swap on a jointed entity model.  For each of the seven part
 * pairs in the swap table it exchanges the old and new parts' mesh pointers
 * (TMD and packet, for both mesh slots) once the colour written to the old part
 * reads back as expected; it then clears the 0x100 swap-request flag, retires
 * the new part and marks the swap finished.
 */
void completePartsSwap(PartsWork *pWork) {
    s32 tmpRgbB;
    s32 tmpTmd;
    s32 tmpTmd2;
    s32 tmpPacket;
    s32 tmpPacket2;
    s32 tmpTmdB;
    s32 tmpTmd2B;
    s32 tmpPacketB;
    s32 tmpPacket2B;
    s32 pairOffset;
    s32 pairsLeft;
    s32 midGrey;
    s32 rgbMask;
    s32 phaseMid;
    u16 flags;
    PartsEntry *pOld;
    PartsEntry *pNew;
    PartsEntry *pParts;

    flags = pWork->flags;
    if (flags & 0x100) {
        pWork->flags = (u16)(flags & 0xFEFF);
        pairsLeft = 7;
        midGrey = 0x404040;
        rgbMask = 0xFFFFFF;
        phaseMid = 1;
        pairOffset = 0xC;
        do {
            pParts = pWork->parts;
            pOld = (PartsEntry *)((u8 *)pParts + (*(gPartsSwapPairs + pairOffset) * 0xAC));
            pNew = (PartsEntry *)((u8 *)pParts + (*(gPartsSwapNew + pairOffset) * 0xAC));
            if (pOld->swapPhase == 0) {
                pOld->rgb = midGrey;
                pNew->rgb = midGrey;
                if ((pOld->rgb & rgbMask) == midGrey) {
                    pOld->swapPhase = phaseMid;
                    tmpTmd = pOld->pTmd;
                    pOld->pTmd = pNew->pTmd;
                    pNew->pTmd = tmpTmd;
                    tmpTmd2 = pOld->pTmd2;
                    pOld->pTmd2 = pNew->pTmd2;
                    pNew->pTmd2 = tmpTmd2;
                    tmpPacket = pOld->pPacket;
                    pOld->pPacket = pNew->pPacket;
                    pNew->pPacket = tmpPacket;
                    tmpPacket2 = pOld->pPacket2;
                    pOld->pPacket2 = pNew->pPacket2;
                    pNew->pPacket2 = tmpPacket2;
                }
            }
            if (pOld->swapPhase == phaseMid) {
                pOld->rgb = 0;
                pNew->rgb = 0x808080;
                if (!(pOld->rgb & rgbMask)) {
                    pOld->swapPhase = 2;
                    pWork->flags &= 0xFEFF;
                    tmpTmdB = pOld->pTmd;
                    pOld->pTmd = pNew->pTmd;
                    pNew->pTmd = tmpTmdB;
                    tmpTmd2B = pOld->pTmd2;
                    pOld->pTmd2 = pNew->pTmd2;
                    pNew->pTmd2 = tmpTmd2B;
                    tmpPacketB = pOld->pPacket;
                    pOld->pPacket = pNew->pPacket;
                    pNew->pPacket = tmpPacketB;
                    tmpPacket2B = pOld->pPacket2;
                    pOld->pPacket2 = pNew->pPacket2;
                    pNew->pPacket2 = tmpPacket2B;
                    tmpRgbB = pOld->rgb;
                    pOld->rgb = pNew->rgb;
                    pNew->rgb = tmpRgbB;
                    pOld->attribute &= ~2;
                    pNew->beFlag = 0;
                }
            }
            pairsLeft -= 1;
            pairOffset -= 2;
        } while (pairsLeft != 0);
    }
}
