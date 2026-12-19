/* identical to func_80064FA8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft cleaned */
s32 func_8002959C(u8 *, s32, s32, s32);
void func_8005BD44(s32, u8 *);

void func_80064F80(u8 *arg0, s32 arg1, s32 arg2) {
    s32 state;

    state = arg0[6];
    if (state == 1) {
        goto block_7;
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
    *(s32 *)(arg0 + 0x14C) = 0x30005;
    arg0[6] = 1;
    *(s32 *)(arg0 + 0x144) = 0;
    *(s16 *)(arg0 + 0x148) = 0;
    arg0[0x1D3] |= 0x80;
    arg0[0x1C0] |= 0x12;
    func_8005BD44(0, arg0);
    *(s32 *)(arg0 + 0) &= ~4;

block_7:
    arg0[6] += func_8002959C(arg0, arg1, arg2, 0x400);
    return;

case2:
    *(s32 *)(arg0 + 4) = 1;
    arg0[0x1D3] = 0;
    arg0[0x1C0] &= 0xED;
    return;
}
