s32 padReceiveActData(void *arg0);
s32 padActConfigReady(void *arg0);
extern s32 (*pPadResetSlot)(void *);

/**
 * Per-frame update of one pad work object. It derives the pad mode nibble from the first
 * byte of the received packet (keeping the previous mode when that byte's high nibble is 0xF),
 * refreshes the processed packet copy, calls the pad callback when the packet or the mode
 * changes, and advances the protocol state machine (the analog/config handshake states are
 * driven by padReceiveActData).
 */
void padUpdateState(PadWork *p) {
    s32 (*handlerFn)(void *);
    s32 i;
    s32 newMode;
    s32 prevMode;
    s32 curState;

    prevMode = p->mode;
    newMode = p->inBuf[0] >> 4;
    p->mode = newMode;
    if (newMode == 0xF) {
        p->mode = prevMode;
    } else {
        p->outBuf[0] = 0;
        p->outBuf[1] = p->inBuf[0];
        for (i = 2; i < (s32)p->packetLen; i++) {
            p->outBuf[i] = p->inBuf[i];
        }
    }
    if (((p->inBuf[1] == 0) && ((p->state != 1) || (p->unk14 != 0)) && (p->unk50 == 0)) ||
        ((padActConfigReady(p) == 0) && (p->unk37 == 0) && (p->unk4A == 0) && (p->mode != prevMode))) {
        pPadResetSlot(p);
    }
    p->unk4A = 0;
    if ((((u32)((p->state - 2) & 0xFF)) < 0xFCU) && (p->inBuf[0] != 0xF3)) {
        pPadResetSlot(p);
    }
    curState = p->state;
    if ((curState == 0) || (curState == 0xFF) || (p->unk36 != 0)) {
        switch (curState) {
        case 0xff:
            break;
        case 0:
            {
                if (p->mode != 0) {
                    p->unk49 = 1;
                    p->state = (u8)(p->state + 1);
                }
            }
            break;
        case 1:
            {
                p->unk47 = 0;
                p->state = (u8)(p->state + 1);
            }
            break;
        case 0xfe:
            {
                p->state = curState + 1;
            }
            break;
        default:
            {
                handlerFn = p->handler;
                    if (handlerFn != NULL) {
                        p->state = (u8)(p->state + handlerFn(p));
                    } else {
                        p->state = (u8)(p->state + padReceiveActData(p));
                    }
            }
            break;
        }
    }
}
