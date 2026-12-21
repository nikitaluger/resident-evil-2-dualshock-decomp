s32 espCall(s32, s16, s32, s16 *);
s32 stageSoundEffect(s32, void *);
extern u16 gPlayerFacingY;

/**
 * Spawns the ESP effects attached to a work object's action state (0x14D):
 * state 1 emits a burst, 0x1A and 0x1B emit hit effects (0x1A offset by the
 * camera yaw). A sequence flag bit also triggers the staged sound effect.
 */
void spawnEffectsByState2(void *pWork) {
    s16 pos[3];
    s32 temp_s0;
    s32 seqFlags;

    if (((u8 *)pWork)[0x14D] == 1) {
        s32 __repair_branch_temp_s0_0;

        __repair_branch_temp_s0_0 = *(s32 *)((u8 *)pWork + 0x198);
        __repair_branch_temp_s0_0 += 0x7AC;
        pos[0] = 0x96;
        pos[1] = 0x514;
        pos[2] = 0;
        espCall(0x01001D00, 0, __repair_branch_temp_s0_0, pos);
        espCall(0x01041000, 0, __repair_branch_temp_s0_0, pos);
        espCall(0x030C1800, 0, __repair_branch_temp_s0_0, pos);
        pos[1] = 0x708;
        espCall(0x030E1000, 0, __repair_branch_temp_s0_0, pos);
        espCall(0x01025000, 0, __repair_branch_temp_s0_0, pos);
        pos[1] = 0x8FC;
        espCall(0x030E1D00, 0, __repair_branch_temp_s0_0, pos);
    }
    if (((u8 *)pWork)[0x14D] == 0x1A) {
        s32 __repair_branch_temp_s0_1;

        __repair_branch_temp_s0_1 = *(s32 *)((u8 *)pWork + 0x198);
        __repair_branch_temp_s0_1 += 0x7AC;
        pos[0] = 0xB8;
        pos[1] = 0x22E;
        pos[2] = -0x50;
        espCall(0x03080D00, 0, __repair_branch_temp_s0_1, pos);
        espCall(0x02020900, (s16)(gPlayerFacingY + 0x514), __repair_branch_temp_s0_1, pos);
    }
    if (((u8 *)pWork)[0x14D] == 0x1B) {
        s32 __repair_branch_temp_s0_2;

        __repair_branch_temp_s0_2 = *(s32 *)((u8 *)pWork + 0x198);
        pos[0] = 0xB8;
        pos[1] = 0x21A;
        pos[2] = -0x50;
        espCall(0x03080D00, 0, __repair_branch_temp_s0_2 + 0x7AC, pos);
    }
    seqFlags = *(*(s32 **)((u8 *)pWork + 0x178));
    if (seqFlags & 0x100000) {
        stageSoundEffect((seqFlags & 0xF0000) | 0x01000001, (u8 *)pWork + 0x38);
    }
}
