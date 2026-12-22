/* identical to func_800983DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef struct PadObj {
    u8 pad0[0x14];
    s32 unk14;
    s32 (*unk18)(void *);
    u8 pad1C[0x14];
    u8 *unk30;
    u8 pad34[0x2];
    u8 unk36;
    u8 unk37;
    u8 pad38[0x4];
    u8 *unk3C;
    u8 pad40[0x4];
    u8 unk44;
    u8 pad45[1];
    u8 unk46;
    s8 unk47;
    u8 pad48[0x1];
    s8 unk49;
    u8 unk4A;
    u8 pad4B[0x5];
    u8 unk50;
    u8 pad51[0x97];
    u8 unkE8;
} PadObj;

s32 padRecvActStep(void *arg0);
s32 isPadTransferBlocked(void *arg0);
extern s32 (*gPadSendCommand)(void *);

/**
 * One step of the pad driver: refreshes the received-button buffer from the raw pad bytes (keeping the
 * previous state when no pad answers), then advances the pad transfer state machine through its idle,
 * request, receive and error steps, calling the registered driver callbacks as the state changes.
 */
void updatePadDriver(PadObj *arg0) {
    s32 (*temp_v0_2)(void *);
    s32 i;
    s32 type;
    s32 prevType;
    s32 state;

    prevType = arg0->unkE8;
    type = arg0->unk3C[0] >> 4;
    arg0->unkE8 = type;
    if (type == 0xF) {
        arg0->unkE8 = prevType;
    } else {
        arg0->unk30[0] = 0;
        arg0->unk30[1] = arg0->unk3C[0];
        for (i = 2; i < (s32)arg0->unk44; i++) {
            arg0->unk30[i] = arg0->unk3C[i];
        }
    }
    if (((arg0->unk3C[1] == 0) && ((arg0->unk46 != 1) || (arg0->unk14 != 0)) && (arg0->unk50 == 0)) ||
        ((isPadTransferBlocked(arg0) == 0) && (arg0->unk37 == 0) && (arg0->unk4A == 0) && (arg0->unkE8 != prevType))) {
        gPadSendCommand(arg0);
    }
    arg0->unk4A = 0;
    if ((((u32)((arg0->unk46 - 2) & 0xFF)) < 0xFCU) && (arg0->unk3C[0] != 0xF3)) {
        gPadSendCommand(arg0);
    }
    state = arg0->unk46;
    if ((state == 0) || (state == 0xFF) || (arg0->unk36 != 0)) {
        switch (state) {
        case 0xff:
            break;
        case 0:
            {
                if (arg0->unkE8 != 0) {
                    arg0->unk49 = 1;
                    arg0->unk46 = (u8)(arg0->unk46 + 1);
                }
            }
            break;
        case 1:
            {
                arg0->unk47 = 0;
                arg0->unk46 = (u8)(arg0->unk46 + 1);
            }
            break;
        case 0xfe:
            {
                arg0->unk46 = state + 1;
            }
            break;
        default:
            {
                temp_v0_2 = arg0->unk18;
                    if (temp_v0_2 != NULL) {
                        arg0->unk46 = (u8)(arg0->unk46 + temp_v0_2(arg0));
                    } else {
                        arg0->unk46 = (u8)(arg0->unk46 + padRecvActStep(arg0));
                    }
            }
            break;
        }
    }
}
