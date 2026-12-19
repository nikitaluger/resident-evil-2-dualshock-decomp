struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
    s16 extra;
};
extern struct SVECTOR D_80011974;
void updateMotionSequence(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_80062954(u8 *arg0, s32 arg1, s32 arg2) {
    struct SVECTOR sp10;
    u16 temp_v0;
    u16 idx;

    sp10 = D_80011974;
    idx = *(u16 *)(arg0 + 0x154) >> 0xD;
    if (arg0[7] == 0) {
        s16 *pSv;

        arg0[7] = 1;
        pSv = (s16 *)&sp10;
        *(s32 *)(arg0 + 0x14C) = pSv[idx] + 0x70000;
        *(u16 *)(arg0 + 0x158) = 0x1E;
    }
    updateMotionSequence(arg0, arg1, arg2, 0x200);
    temp_v0 = *(u16 *)(arg0 + 0x158) - 1;
    *(u16 *)(arg0 + 0x158) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        *(s16 *)(arg0 + 6) = 3;
    }
}
