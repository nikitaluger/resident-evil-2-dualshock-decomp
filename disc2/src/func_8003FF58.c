/* identical to func_8003FF3C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8002959C(u8 *, s32, s32, s32);
void func_80016200(u8 *, s32, s32);
void func_80039498(s32, s32);
void func_80039530(s32, s32, s32);
void func_800395D4(s32, s32, s32, s32);
void func_8005BA00(s32, void *);

void func_8003FF58(u8 *arg0, s32 arg1, s32 arg2) {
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
    arg0[0x1D3] |= 0x80;
    func_8005BA00(0x04030001, arg0 + 0x38);
    arg0[0x1C0] = 1;
    func_80039498(3, 0);
    func_80039530(8, 0xC8, 0);
    func_800395D4(0x5A, 0xC8, 0, 8);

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
