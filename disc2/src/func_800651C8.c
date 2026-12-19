/* identical to func_800651F0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800CFB2C[];
u32 func_8002959C(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
void func_8005BD44(s32 arg0, u8 *arg1);
void func_80016200(u8 *pEm, u32 Mode, u32 Foot_no);

void func_800651C8(u8 *arg0, u32 arg1, u32 arg2) {
    s32 state;

    state = arg0[6];
    if (state == 1) {
        goto block_7;
    }
    if (state < 2) {
        if (state == 0) {
            goto init;
        }
        goto end;
    }
    if (state == 2) {
        goto case2;
    }
    goto end;

init:
    *(s32 *)(arg0 + 0x14C) = 0x70002;
    arg0[6] = 1;
    *(s32 *)(arg0 + 0x144) = 0;
    *(s16 *)(arg0 + 0x148) = 0;
    arg0[0x1C0] = 1;
    arg0[0x1D3] |= 0x80;
    func_8005BD44(3, arg0);
    *(D_800CFB2C + 0) |= 0x04000000;

block_7:
    arg0[6] += func_8002959C(arg0, arg1, arg2, 0x200);
    goto end;

case2:
    *(s32 *)(arg0 + 4) = 7;

end:
    if (arg0[0x14E] == 0) {
        func_80016200(arg0, 0, 1);
    }
}
