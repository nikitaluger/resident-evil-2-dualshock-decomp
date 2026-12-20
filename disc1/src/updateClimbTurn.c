extern u16 Room_player_flg[];
s32 getTurnDirection(u8 *arg0, s32 arg1, s32 arg2, s16 arg3);
void turnTowardPoint(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSE(s32 arg0, s32 arg1, u8 *arg2);
void updateMotionSequence(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

s32 updateClimbTurn(u8 *arg0, s32 arg1, s32 arg2) {
    s32 temp_v1;

    if (getTurnDirection(arg0, *(s16 *)(arg0 + 0x1C4), *(s16 *)(arg0 + 0x1C6), 0x15E) == 0) {
        return 1;
    }
    turnTowardPoint(arg0, *(s16 *)(arg0 + 0x1C4), *(s16 *)(arg0 + 0x1C6), *(s16 *)(arg0 + 0x1D4));
    temp_v1 = *(*(s32 **)(arg0 + 0x178));
    if (temp_v1 & 0x4000) {
        playFootstepSE(0, (((u32)(temp_v1 & 0x2000) >> 0xD) * 3) + 4, arg0);
        Room_player_flg[0] |= 2;
    }
    updateMotionSequence(arg0, arg1, arg2, 0x200);
    return 0;
}
