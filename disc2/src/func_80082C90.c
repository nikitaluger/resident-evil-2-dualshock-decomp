/* identical to func_80082CD8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D780C;
void func_800835F0(u8 arg0);
s32 func_80083648(s32 arg0, s32 arg1);
extern char D_800CBC88[];
extern char D_800CBC96[];
extern char D_800CBC98[];
extern char D_800CBC9C[];
extern char D_800CBCA0[];
extern s16 D_800DCC02;
extern u8 D_800D780C;

s32 func_80082C90(s32 arg0_in, s32 arg1_in, s32 arg2_in, s32 arg3_in) {
    volatile u64 scratch;
    s16 arg0;
    s16 arg1;
    s16 arg2;
    s32 arg3;
    s32 temp_a1;
    s32 var_s0;
    s32 var_s1;
    u8 temp_a0;
    arg0 = arg0_in;
    arg1 = arg1_in;
    arg2 = arg2_in;
    arg3 = arg3_in;

    var_s0 = 0;
    var_s1 = 0;
    if (D_800D780C != 0) {
        do {
            temp_a0 = var_s0 & 0xFF;
            temp_a1 = temp_a0 * 0x36;
            if ((*(s16 *)(D_800CBC96 + temp_a1) == (arg3 & 0xFFFF)) && (*(s16 *)(D_800CBC9C + temp_a1) == arg2) && (*(s16 *)(D_800CBC98 + temp_a1) == arg0) && (*(s16 *)(D_800CBCA0 + temp_a1) == arg1)) {
                if (*(s16 *)(D_800CBC88 + temp_a1) == 0xFF) {
                    var_s1 += 1;
                    func_800835F0(temp_a0);
                    var_s0 += 1;
                } else {
                    D_800DCC02 = var_s0 & 0xFF;
                    func_80083648(0, temp_a1);
                    var_s1 += 1;
                    goto block_9;
                }
            } else {
block_9:
                var_s0 += 1;
            }
        } while ((u32) ((temp_a1 = var_s0) & 0xFF) < (u8) D_800D780C);
    }
    return var_s1;
}
