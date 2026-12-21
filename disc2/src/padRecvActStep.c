/**
 * Pad driver receive-act state machine step: reads act data from the current act record,
 * accumulates the act size, and on completion either errors out (state 0xFE) or loads
 * the act info and returns to state 2.
 */
typedef struct {
    u8 pad_0[3];
    u8 act0;
    u8 act1;
    u8 act2;
    u8 act3;
} PadAct;

typedef struct {
    u8 pad_0[0x3C];
    PadAct * volatile act;
    u8 pad_40[6];
    u8 state;
    u8 recvCount;
    u8 pad_48[1];
    s8 flags;
    u8 pad_4A[0xE3 - 0x4A];
    u8 f_E3;
    u8 f_E4;
    u8 pad_E5[1];
    s16 actValue;
    u8 f_E8;
    u8 actType;
    u8 actMax;
    u8 pad_EB[1];
    s32 actTotal;
} PadObj;

s32 padCalcActTotal(PadObj *arg0);
void padLoadActInfo(PadObj *arg0, PadObj *arg1);

s32 padRecvActStep(PadObj *arg0) {
    u8 temp_v0;
    u8 state;
    PadAct *temp_v0_2;

    state = arg0->state;
    switch (state) {
    case 2:
        arg0->f_E3 = arg0->act->act0;
        arg0->f_E4 = arg0->act->act1;
        arg0->actValue = 0;
        arg0->actType = arg0->act->act2;
        arg0->actMax = arg0->act->act3;
        arg0->actTotal = 0;
        break;
    case 3:
        temp_v0_2 = arg0->act;
        {
            s32 b4 = temp_v0_2->act1;
            s32 b5 = temp_v0_2->act2;
            arg0->recvCount = 0;
            arg0->actValue = (s16)(b5 + (b4 << 8));
        }
        break;
    case 4:
        arg0->actTotal += 8 + ((arg0->act->act1 + 3) & 0x1FC);
        temp_v0 = arg0->recvCount + 1;
        arg0->recvCount = temp_v0;
        if ((u32) (temp_v0 & 0xFF) < (u8) arg0->actMax) {
            return 0;
        }
        if (padCalcActTotal(arg0) >= 0x81) {
            arg0->state = 0xFEU;
            arg0->flags = 2;
        } else {
            arg0->state = 0xFFU;
            padLoadActInfo(arg0, (PadObj *)((u8 *)arg0 + 0x63));
            arg0->state = 2U;
        }
        return 0;
    default:
        break;
    }
    return 1;
}
