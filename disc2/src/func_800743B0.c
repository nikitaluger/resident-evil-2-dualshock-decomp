/* identical to func_800743F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SPRT {
    u8 tag[4];
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x;
    s16 y;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 w;
    s16 h;
};
extern u8 D_800CE598[];
extern s16 D_800D5BEC;
extern s16 D_800D5BEE;
extern u16 D_800AB044[][2];
extern u16 D_800AB046[][2];
extern u8 D_800D69C8[];
extern u8 D_800D6AB8[];
s32 func_8008F7E0(s32 arg0, s32 arg1);
void func_8008F8D0(u32 *arg0, struct SPRT *arg1);

void func_800743B0(void) {
    register struct SPRT *sp;
    register u32 count;
    s32 temp_s3;
    s32 temp_fp;
    u32 *ot;
    u8 *temp_x;
    register u8 *temp_v0p;
    s32 var_s0;
    s32 var_s1_2;
    u8 *temp_s7;
    u8 *var_s1;
    u8 *temp_a1;
    s32 temp_s4;
    s32 temp_s5;

    sp = (struct SPRT *)0x8019B800;
    count = 8;
    temp_s3 = D_800D5BEC;
    temp_fp = D_800D5BEE;
    ot = (u32 *)(((&D_800CE598[0]) - 0x23F0) + (D_800CE598[0] << 5));
    if (D_800CE598[0] != 0) {
        sp++;
    }
    do {
        count -= 1;
        sp->x = (s16)(D_800AB044[count][0] + temp_s3);
        sp->y = (s16)(D_800AB046[count][0] + temp_fp);
        func_8008F8D0(ot, sp);
        sp += 2;
    } while (count >= 5U);
    func_8008F8D0(ot, (struct SPRT *)((D_800CE598[0] * 0xC) + D_800D69C8));
    temp_s7 = D_800D69C8 - 0xE10;
    do {
        count -= 1;
        if (temp_s7[0] != 0) {
            sp->r0 = 0x28;
            sp->g0 = 0x28;
            sp->b0 = 0x28;
        } else {
            if (temp_s7[-2] == count) {
                if (temp_s7[-0xF] >= 3U) {
                    sp->r0 = 0x80;
                    sp->g0 = 0x40;
                    sp->b0 = 0x40;
                } else {
                    sp->r0 = 0x80;
                    sp->g0 = 0x80;
                    sp->b0 = 0x80;
                }
            } else {
                sp->r0 = 0x28;
                sp->g0 = 0x28;
                sp->b0 = 0x28;
            }
        }
        sp->x = (s16)(D_800AB044[count][0] + temp_s3);
        sp->y = (s16)(D_800AB046[count][0] + temp_fp);
        sp->clut = (u16)func_8008F7E0(0x100, 0x1F0);
        func_8008F8D0(ot, sp);
        sp += 2;
    } while (count != 0);
    func_8008F8D0(ot, (struct SPRT *)((D_800CE598[0] * 0xC) + D_800D6AB8));
}
