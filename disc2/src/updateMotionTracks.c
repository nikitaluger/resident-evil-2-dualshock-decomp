/* identical to updateMotionTracks in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gMotionWork;
extern u8 g_motionFlags[];
s32 sinQ12(s32 arg0);
s32 cosQ12(s32 arg0);

/**
 * Updates the four motion-work tracks for the current entity: each track eases its two angles toward
 * their target values (0x1000 wraps back to 0), computes sin/cos-based rotation offsets when a track
 * is moving, and clears the shared motion flag when a track settles. Called once per frame from the
 * motion update code.
 */
void updateMotionTracks(void) {
    u32 temp_v0;
    u32 temp_v1;
    u32 temp_v1_2;
    u32 var_v0;
    u32 slot;
    u8 *work;
    s16 temp_v0_2;
    s16 temp_v1_3;
    u8 *workBase;
    u8 *flagPtr;

    workBase = (u8 *)(gMotionWork + 0x76);
    for (slot = 0; slot < 4U; slot++) {
        work = workBase + slot * 0x248;
        temp_v0 = *(u32 *)(work + 0x17A);
        temp_v1 = *(u32 *)(work + 0x17E);
        if (temp_v0 == temp_v1) {
            if (temp_v1 == 0x1000) {
                *(u32 *)(work + 0x17A) = 0;
                *(u32 *)(work + 0x17E) = 0;
            }
            flagPtr = g_motionFlags;
            *flagPtr &= 0xFE;
        } else {
            if ((temp_v0 >= 0xC00U) && (temp_v1 == 0)) {
                *(u32 *)(work + 0x17E) = 0x1000;
            }
            if ((*(u32 *)(work + 0x17A) == 0) && (*(u32 *)(work + 0x17E) >= 0xC00U)) {
                *(u32 *)(work + 0x17A) = 0x1000;
            }
            temp_v1_2 = *(u32 *)(work + 0x17A);
            var_v0 = (temp_v1_2 >= *(u32 *)(work + 0x17E)) ? (temp_v1_2 - 0x40) : (temp_v1_2 + 0x40);
            *(u32 *)(work + 0x17A) = var_v0;
            *(s32 *)(work - 0x3E) = (sinQ12(*(volatile s32 *)(work + 0x17A)) * 0x8CA) >> 0xC;
            *(s32 *)(work - 0x36) = (cosQ12(*(volatile s32 *)(work + 0x17A)) * 0x8CA) >> 0xC;
        }
        temp_v0_2 = *(s16 *)(work + 0);
        temp_v1_3 = *(s16 *)(work + 0xE8);
        if (temp_v0_2 == temp_v1_3) {
            if (temp_v0_2 == 0x1000) {
                *(s16 *)(work + 0) = 0;
                *(s16 *)(work + 0xE8) = 0;
            }
            *(s16 *)(work + 0xD0) = 0;
        } else {
            if ((temp_v1_3 == 0) && (temp_v0_2 >= 0xBB9)) {
                *(s16 *)(work + 0xE8) = 0x1000;
            }
            if ((*(s16 *)(work + 0) == 0) && (*(s16 *)(work + 0xE8) >= 0xBB9)) {
                *(s16 *)(work + 0) = 0x1000;
            }
            if (*(s16 *)(work + 0xD0) == 0) {
                *(s16 *)(work + 0xD0) = (s16)((*(s16 *)(work + 0xE8) - *(s16 *)(work + 0)) / 16);
            }
            *(s16 *)(work + 0) = (s16)((u16)*(s16 *)(work + 0) + (u16)*(s16 *)(work + 0xD0));
        }
    }
}
