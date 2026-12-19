extern u16 Room_player_flg[];

void turnAngleToward(u8 *arg0, s16 arg1, s16 arg2);
s32 angleRemaining(void *pEm, s32 Dir, s32 Add_dir);
u32 updateMotionSequence(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSE(s32 arg0, s32 arg1, u8 *arg2);

s32 func_80066D24(u8 *arg0, s32 arg1, s32 arg2) {
    s32 temp_v1;

    if (angleRemaining(arg0, *(s16 *)(arg0 + 0x1C4), 0x80) == 0) {
        return 1;
    }
    turnAngleToward(arg0, *(s16 *)(arg0 + 0x1C4), *(s16 *)(arg0 + 0x1C6));
    temp_v1 = *(*(s32 **)(arg0 + 0x178));
    if (temp_v1 & 0x4000) {
        playFootstepSE(0, (((u32)(temp_v1 & 0x2000) >> 0xD) * 3) + 4, arg0);
        Room_player_flg[0] |= 2;
    }
    updateMotionSequence(arg0, arg1, arg2, 0x200);
    return 0;
}
