/* identical to func_8003E1DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_80010EF8[]; /* jump table */
extern s32 D_800CFB90[];
extern s32 D_800CFB94;
extern s8 D_800D5BB8;
extern s8 D_800DF300;
extern s32 D_800DF344;

s32 func_8002959C(u8 *, s32, s32, s32);

void func_8003E1F8(u8 *arg0, s32 arg1, s32 arg2) {
    switch (arg0[6]) {
    case 0:
        *(s32 *)(arg0 + 0x14C) = 0x70006;
        arg0[6] = 1;
        *(s32 *)(arg0 + 0x144) = 0;
        D_800CFB90[0] |= 0xC0;
        /* fallthrough */
    case 1:
        arg0[6] += func_8002959C(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        D_800D5BB8 = 2;
        D_800DF300 = 1;
        D_800CFB90[0] |= 0x8000;
        D_800DF344 = D_800CFB94;
        arg0[6] = 3;
        break;
    case 3:
        break;
    case 4:
        *(s32 *)(arg0 + 0x14C) = 0x70006;
        arg0[6] = 5;
        /* fallthrough */
    case 5:
        arg0[6] += func_8002959C(arg0, arg1, arg2, 0x10200);
        break;
    case 6:
        *(s32 *)(arg0 + 4) = 1;
        D_800CFB90[0] &= ~0x80;
        D_800CFB90[0] &= ~0x40;
        break;
    }
}
