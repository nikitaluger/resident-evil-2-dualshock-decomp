/**
 * Advances the parts-swap transition of a jointed entity model.
 * For each of the seven part pairs in gPartsSwapPairs/gPartsSwapNew, the old
 * part's colour is stepped up (and the new part's down) until the old part
 * reaches mid grey 0x404040, at which point their mesh pointers (TMD and
 * packet, for both mesh slots) are exchanged.  The colours then step back the
 * other way; when the old part reaches black the new part's colour is handed
 * over, the old part's attribute bit 1 is cleared, the new part is retired,
 * and the swap flag 0x200 in the work flags is cleared.
 */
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
    s16 swapPhase;  /* 0x84: 0 = idle, 1 = fading in, 2 = done */
} PartsEntry;

typedef struct PartsWork {
    u8 pad_00[0x10E];
    u16 flags;      /* 0x10E: 0x200 = parts swap in progress */
    u8 pad_110[0x88];
    PartsEntry *parts; /* 0x198: part array */
} PartsWork;

extern u8 gPartsSwapPairs[]; /* seven part indices: the old part of each pair */
extern u8 gPartsSwapNew[]; /* gPartsSwapPairs + 1: the new part of each pair */

void updatePartsSwap(PartsWork *pWork) {
    s32 tmpTmd;
    s32 tmpTmd2;
    s32 tmpPacket;
    s32 tmpPacket2;
    s32 tmpTmdB;
    s32 tmpTmd2B;
    s32 tmpPacketB;
    s32 tmpPacket2B;
    s32 tmpRgbB;
    s32 pairOffset;
    s32 pairsLeft;
    s32 colorStep;
    s32 rgbMask;
    s32 phaseMid;
    PartsEntry *pOld;
    PartsEntry *pNew;
    PartsEntry *pParts;

    if (pWork->flags & 0x200) {
        pairsLeft = 7;
        colorStep = 0x10101;
        rgbMask = 0xFFFFFF;
        phaseMid = 1;
        pairOffset = 0xC;
        do {
            pParts = pWork->parts;
            pOld = (PartsEntry *)((u8 *)pParts + (*(gPartsSwapPairs + pairOffset) * 0xAC));
            pNew = (PartsEntry *)((u8 *)pParts + (*(gPartsSwapNew + pairOffset) * 0xAC));
            if (pOld->swapPhase == 0) {
                pOld->rgb += colorStep;
                pNew->rgb -= colorStep;
                if ((pOld->rgb & rgbMask) == 0x404040) {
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
                pOld->rgb += 0xFFFEFEFF;
                pNew->rgb += colorStep;
                if (!(pOld->rgb & rgbMask)) {
                    pOld->swapPhase = 2;
                    pWork->flags &= 0xFDFF;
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
