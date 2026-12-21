extern s32 *gSeqChannelTable[];
s32 readSeqDeltaTime(s32 arg0, s16 arg1);
extern void (*D_800CBC50)(s16, s16, u8);
extern void (*D_800CBC54)(s16, s16, u8);
extern void (*D_800CBC58)(s16, s16, u8);
extern void (*D_800CBC5C)(s16, s16, u8);
extern void (*D_800CBC60)(s16, s16, u8);
extern void (*D_800CBC64)(s16, s16, u8);
extern void (*D_800CBC68)(s16, s16, u8);
extern void (*D_800CBC6C)(s16, s16, u8);
extern void (*D_800CBC70)(s16, s16, u8);
extern void (*D_800CBC74)(s16, s16, u8);
extern void (*D_800CBC78)(s16, s16, s32);

/**
 * Handles one MIDI control-change event for a sequence channel. It reads the parameter byte from the
 * channel's stream and dispatches it to the handler registered for that control number (volume, pan,
 * expression, sustain, NRPN, reverb, ...), falling back to updating the channel's running parameter
 * state.
 */
void seqHandleControlChange(s16 arg0, s16 arg1, s32 arg2) {
    s32 ctrlNo;
    u8 *pSeq;
    u8 value;
    u8 *pVoice;
    s16 a0s;
    s16 a1s;

    a0s = arg0;
    a1s = arg1;
    pVoice = (u8 *)gSeqChannelTable[a0s] + a1s * 0xB0;
    pSeq = *(u8 **)pVoice;
    ctrlNo = arg2 & 0xFF;
    *(u8 **)pVoice = pSeq + 1;
    value = *pSeq;

    switch (ctrlNo) {
    case 0x0:
        *(pVoice + 0x26) = value;
        *(s32 *)(pVoice + 0x90) = readSeqDeltaTime(a0s, a1s);
        return;
    case 0x6:
        D_800CBC50(a0s, a1s, value);
        return;
    case 0x7:
        D_800CBC54(a0s, a1s, value);
        return;
    case 0xA:
        D_800CBC58(a0s, a1s, value);
        return;
    case 0xB:
        D_800CBC5C(a0s, a1s, value);
        return;
    case 0x40:
        D_800CBC60(a0s, a1s, value);
        return;
    case 0x5B:
        D_800CBC74(a0s, a1s, value);
        return;
    case 0x62:
        D_800CBC64(a0s, a1s, value);
        return;
    case 0x63:
        D_800CBC68(a0s, a1s, value);
        return;
    case 0x64:
        D_800CBC6C(a0s, a1s, value);
        return;
    case 0x65:
        D_800CBC70(a0s, a1s, value);
        return;
    case 0x79:
        ((void (*)(s16, s16))D_800CBC78)(a0s, a1s);
        return;
    default:
        *(s32 *)(pVoice + 0x90) = readSeqDeltaTime((s16)arg0, (s16)arg1);
        return;
    }
}
