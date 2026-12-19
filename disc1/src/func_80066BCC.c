extern u16 Room_player_flg[];
s32 SquareRoot0(s32 arg0);
void moveByFacingXZ(void *arg0, s32 arg1);
void turnTowardPoint(u8 *pEm, s32 Vec_x, s32 Vec_z, s32 Add_dir);
void playFootstepSE(s32 arg0, s32 arg1, u8 *arg2);
void updateMotionSequence(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

s32 func_80066BCC(u8 *arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v0_2;

    turnTowardPoint(arg0, *(s16 *)(arg0 + 0x1C4), *(s16 *)(arg0 + 0x1C6), (1 - (((u16)*(u16 *)(arg0 + 0x144) >> 0xF) * 2)) * *(s16 *)(arg0 + 0x1D4));
    moveByFacingXZ(arg0, 0);
    temp_a1 = *(*(s32 **)(arg0 + 0x178));
    if (temp_a1 & 0x4000) {
        if (arg0[5] == 5) {
            playFootstepSE(1, (((u32)(temp_a1 & 0x2000) >> 0xD) * 3) + 4, arg0);
            Room_player_flg[0] |= 4;
        } else {
            playFootstepSE(0, (((u32)(temp_a1 & 0x2000) >> 0xD) * 3) + 4, arg0);
            Room_player_flg[0] |= 2;
        }
    }
    updateMotionSequence(arg0, arg1, arg2, 0x200);
    temp_v0 = *(s32 *)(arg0 + 0x38) - *(s16 *)(arg0 + 0x1C4);
    temp_v0_2 = *(s32 *)(arg0 + 0x40) - *(s16 *)(arg0 + 0x1C6);
    return SquareRoot0((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2)) < 0x64;
}
