/* identical to func_8007746C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { s32 m[5]; s32 v[3]; } S10;
typedef struct { s32 v[8]; } S30;

s32 func_8008F2D4(s32, s32);
void func_8008D4F4(void *, void *);
s32 func_8008D5DC(s32);
void func_8008D9FC(void *, void *);
void func_8008DB0C(void *, u16 *, s32 *);
void func_8008E16C(void *, void *);
void func_8008E1AC(void *, void *);

void func_80077424(s32 *arg0, s16 *arg1, s16 *arg2, void *arg3) {
    S10 sp10;
    S30 sp30;
    u16 sp50[3];
    s32 sp58[4];
    s16 temp_v0;
    s16 temp_a0;
    s16 temp_a1;
    s32 temp_s0;
    s32 var_a2;
    s32 temp_lo;
    s32 var_v1;

    sp10.v[0] = arg0[0];
    sp10.v[1] = arg0[1];
    sp10.v[2] = arg0[2];
    func_8008E1AC(arg3, sp10.m);
    func_8008D9FC(sp10.m, arg2);
    func_8008D4F4(arg2, arg2);
    temp_v0 = arg2[2];
    temp_a0 = arg2[5];
    temp_a1 = arg2[8];
    temp_s0 = temp_v0 * temp_v0;
    temp_s0 += temp_a0 * temp_a0;
    temp_s0 += temp_a1 * temp_a1;
    temp_s0 = (temp_v0 << 12) / (temp_s0 / 0x1000);
    arg1[0] = func_8008F2D4(-temp_a0, temp_a1);
    var_v1 = temp_s0 * temp_s0;
    if (var_v1 < 0) {
        var_v1 += 0xFFF;
    }
    arg1[1] = func_8008F2D4(temp_s0, func_8008D5DC(0x1000 - (var_v1 >> 12)));
    arg1[2] = 0;
    sp10.v[0] = 0;
    sp10.v[1] = 0;
    sp10.v[2] = 0;
    func_8008E1AC(arg1, sp10.m);
    func_8008E16C(sp10.m, sp30.v);
    sp50[0] = *(u16 *)((u8 *)arg2 + 0x0);
    sp50[1] = *(u16 *)((u8 *)arg2 + 0x6);
    sp50[2] = *(u16 *)((u8 *)arg2 + 0xC);
    func_8008DB0C(sp30.v, sp50, sp58);
    arg1[2] = func_8008F2D4(sp58[1], sp58[0]);
}
