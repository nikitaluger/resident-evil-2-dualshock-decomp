extern s32 D_80010EF8[]; /* jump table */
extern s32 gStatusFlags[];
extern s32 gStopFlags;
extern s8 St_type;
extern s8 D_800DF348;
extern s32 D_800DF38C;

s32 updateMotionSequence(u8 *, s32, s32, s32);

void func_8003E1DC(u8 *arg0, s32 arg1, s32 arg2) {
    switch (arg0[6]) {
    case 0:
        *(s32 *)(arg0 + 0x14C) = 0x70006;
        arg0[6] = 1;
        *(s32 *)(arg0 + 0x144) = 0;
        gStatusFlags[0] |= 0xC0;
        /* fallthrough */
    case 1:
        arg0[6] += updateMotionSequence(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        St_type = 2;
        D_800DF348 = 1;
        gStatusFlags[0] |= 0x8000;
        D_800DF38C = gStopFlags;
        arg0[6] = 3;
        break;
    case 3:
        break;
    case 4:
        *(s32 *)(arg0 + 0x14C) = 0x70006;
        arg0[6] = 5;
        /* fallthrough */
    case 5:
        arg0[6] += updateMotionSequence(arg0, arg1, arg2, 0x10200);
        break;
    case 6:
        *(s32 *)(arg0 + 4) = 1;
        gStatusFlags[0] &= ~0x80;
        gStatusFlags[0] &= ~0x40;
        break;
    }
}
