struct SWalkMot {
    s16 a;
    s16 b;
    s16 c;
};
extern struct SWalkMot D_80010ED8;
extern s32 D_800CFB90[];
extern u16 D_800CFBAE[];
void func_800152C8(u8 *arg0, s32 arg1);
void func_80015E7C(u8 *arg0, u8 *arg1, u8 *arg2, u32 arg3);
void func_8002959C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8005C018(s32 arg0, s32 arg1, u8 *arg2);
s32 func_80015FE8(void);
void func_8001BF10(s32 arg0, s16 arg1, void *arg2, s16 *arg3);

/**
 * Updates a walking actor each frame: it initializes the walk motion and speed on the first call,
 * drives the motion velocity and sequence, plays footstep sounds and spawns foot-dust ESP particles,
 * damps the speed when the actor is below the floor, then moves the actor along its facing direction.
 */
void func_8003CBF8(u8 *arg0) {
    struct SWalkMot walkMot;
    s16 espPos[3];
    s32 moveFlags;
    s32 motSpeed;
    s32 statusTmp;
    u8 state;
    u8 *pSinParts;
    u8 *pSinParts2;

    walkMot = D_80010ED8;
    state = arg0[6];
    if (state != 0) {
        if (state == 1) {
            goto block_4;
        }
        goto block_end;
    }
    motSpeed = ((s16 *)(&walkMot))[*(s8 *)(arg0 + 0x151)];
    arg0[6] = 1;
    *(s32 *)(arg0 + 0x14C) = motSpeed + 0x70000;
    statusTmp = D_800CFB90[0] & ~0x80;
    statusTmp &= ~0x40;
    D_800CFB90[0] = statusTmp;
    {
        extern u16 D_800CFBAC[];
        u16 f_tmp;
        f_tmp = D_800CFBAE[0];
        D_800CFBAC[1] = f_tmp | 2;
    }
block_4:
    func_80015E7C(arg0, *(u8 **)(arg0 + 0x180), *(u8 **)(arg0 + 0x184), 0);
    func_8002959C(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184), 0x200);
    moveFlags = *(*(s32 **)(arg0 + 0x178));
    if (moveFlags & 0x4000) {
        func_8005C018(0, (((u32)(moveFlags & 0x2000)) >> 0xD) * 3 + 4, arg0);
        D_800CFBAE[0] |= 2;
    }
    if ((*(s16 *)(arg0 + 0x10C) != 0) && (*(u8 *)(arg0 + 0x14D) & 1)) {
        pSinParts = *(u8 **)(arg0 + 0x198);
        espPos[0] = 0;
        espPos[1] = 0x12C;
        espPos[2] = 0;
        if (*(s16 *)(arg0 + 0x10C) < (*(s32 *)(pSinParts + 0x7C4) + 0x12C)) {
            func_8001BF10(((func_80015FE8() * 4) + 0x60C) | 0x1A000000, *(s16 *)(arg0 + 0x76), pSinParts + 0x7AC, espPos);
        }
        pSinParts2 = *(u8 **)(arg0 + 0x198);
        if (*(s16 *)(arg0 + 0x10C) < (*(s32 *)(pSinParts2 + 0x9C8) + 0x12C)) {
            func_8001BF10(((func_80015FE8() * 4) + 0x60C) | 0x1A000000, *(s16 *)(arg0 + 0x76), pSinParts2 + 0x9B0, espPos);
        }
    }
block_end:
    if (*(s16 *)(arg0 + 0x10C) < (*(s16 *)(arg0 + 0x1C2) - 0x1F4)) {
        *(u16 *)(arg0 + 0x144) = *(u16 *)(arg0 + 0x144) - ((s16)(*(u16 *)(arg0 + 0x144)) / 3);
    }
    func_800152C8(arg0, 0);
}
