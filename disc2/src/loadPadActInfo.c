/* Pad descriptor parser, shared with the scene pad driver. */
typedef struct PadActEntry {
    u8 func;
    s8 sub;
    u8 size;
    u8 curr;
    s8 sign;
} PadActEntry;
typedef struct PadCombEntry {
    u8 count;
    u8 pad01[3];
    u8 *list;
} PadCombEntry;
typedef struct PadPort {
    s16 *idTable;
    PadActEntry *actTable;
    PadCombEntry *combTable;
    u8 pad0C[0x30];
    u8 *pBuf;
    u8 pad40[6];
    u8 state;
    u8 index;
    u8 remain;
    s8 cmd;
    u8 pad4A[0x99];
    u8 idCount;
    u8 padE4[5];
    u8 actCount;
    u8 combCount;
} PadPort;
extern u8 *g_padActWritePtr;
/**
 * Parses the descriptor data a controller sent back into the pad port's tables,
 * driven by the port's transfer state: state 2 stores the 16-bit id list, state 3
 * the 5-byte actuator entries, state 4 the variable-length combination entries.
 * Returns 1 when a table is complete, 0 while more data is needed.
 */
s32 loadPadActInfo(PadPort *port) {
    s32 n;
    u8 *pSrc;
    PadCombEntry *pComb;
    u8 *pDst;
    u8 lenByte;
    u8 **ppWritePtr;
    switch (port->state) {
    case 2:
        port->idTable[port->index] = port->pBuf[5] + (port->pBuf[4] << 8);
        port->index++;
        if ((u8)port->index >= port->idCount) {
            port->index = 0;
            return 1;
        }
        return 0;
    case 3:
        {
            PadActEntry *pAct = port->actTable + port->index;
            pAct->func = port->pBuf[4];
            pAct->sub = port->pBuf[5] & 0x7F;
            pAct->size = port->pBuf[6];
            pAct->curr = port->pBuf[7];
            { s32 t = port->pBuf[5]; pAct->sign = t >> 7; }
        }
        port->index++;
        if ((u8)port->index >= port->actCount) {
            port->index = 0;
            port->remain = 0;
            goto ret1;
        }
        return 0;
    case 4:
        pComb = port->combTable + port->index;
        if (port->remain == 0) {
            n = 3;
            lenByte = port->pBuf[4];
            port->remain = lenByte;
            pComb->count = lenByte;
            pSrc = port->pBuf + 5;
            if (port->index == 0) {
                pDst = (u8 *)(port->combTable + port->combCount);
            } else {
                pDst = (pComb - 1)->list + (((pComb - 1)->count + 3) & 0x1FC);
            }
            pComb->list = pDst;
            g_padActWritePtr = pDst;
        } else {
            pSrc = port->pBuf + 2;
            n = 6;
        }
        if (--n != -1) {
            ppWritePtr = &g_padActWritePtr;
            do {
                u8 *dp;
                if (port->remain == 0) break;
                dp = *ppWritePtr;
                *dp = *pSrc++;
                *ppWritePtr = dp + 1;
                port->remain--;
            } while (--n != -1);
        }
        if (port->remain != 0) {
            return 0;
        }
        port->index++;
        if ((u8)port->index < port->combCount) {
            port->remain = 0;
        } else {
            port->cmd = 6;
            port->state = 0xFE;
            return 0;
        }
        return 0;
    }
ret1:
    return 1;
}
