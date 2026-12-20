extern s16 Save_stage_no;
extern s16 Room_no[];
void setFlagBit(s32 arg0, u32 arg1);
s32 getRoomBgmId(s16 arg0, s16 arg1);

void St_room_set(void) {
    register u32 flag;
    register s16 *pRoomNo;

    flag = 0;
    switch (Save_stage_no) {
    case 0:
        break;
    case 1:
        flag = 0x1E;
        break;
    case 2:
        flag = 0x3A;
        break;
    case 3:
        flag = 0x48;
        break;
    case 4:
        flag = 0x59;
        break;
    case 5:
        flag = 99;
        break;
    case 6:
        flag = 0x7B;
        break;
    }
    pRoomNo = &Room_no[0];
    flag += *pRoomNo;
    setFlagBit((s32)pRoomNo + 0xEE, flag);
    flag = getRoomBgmId(Save_stage_no, *pRoomNo);
    setFlagBit((s32)pRoomNo + 0xEA, flag);
}
