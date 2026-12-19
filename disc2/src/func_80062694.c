/* identical to func_800626BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80015558(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);
u32 func_8002959C(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
void func_80042A84(u8 *arg0);

void func_80062694(u8 *arg0, s32 arg1, s32 arg2) {
    s32 state;
    s32 temp;
    u8 *pTgt;

    state = arg0[7];
    if (state == 1) {
        goto block_9;
    }
    if (state < 2) {
        if (state == 0) {
            goto init;
        }
        return;
    }
    if (state == 2) {
        goto case2;
    }
    return;

init:
    arg0[7] = 1;
    *(s32 *)(arg0 + 0x14C) = 0x70009;
    arg0[0x16B] = 6;
    arg0[0x1C0] |= 0x12;
    temp = *(s16 *)(arg0 + 0x10C);
    *(u16 *)(arg0 + 0x21C) |= 0x4000;
    if ((temp != 0) && (temp < *(s16 *)(arg0 + 0x1C2))) {
        func_80042A84(arg0);
    }

block_9:
    pTgt = *(u8 **)(arg0 + 0x1B4);
    if (pTgt != arg0) {
        func_80015558(arg0, *(s32 *)(pTgt + 0x38), *(s32 *)(pTgt + 0x40), 0xD8);
    }
    arg0[7] += func_8002959C(arg0, arg1, arg2, 0x200);
    return;

case2:
    *(s16 *)(arg0 + 6) = 1;
    arg0[0x14E] = 7;
    return;
}
