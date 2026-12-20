void func_80010778(s32 *arg0, f32 unused_parameter, s32 *arg1, u32 arg2) {
    s32 temp_t1;
    s32 temp_t2;
    s32 temp_t3;

    arg2 = (u32)arg1 + arg2;
__repair_rows:
    temp_t1 = arg1[1];
    temp_t2 = arg1[2];
    temp_t3 = arg1[3];
    arg0[0] = arg1[0];
    {
        s32 old, add, sum;
        do { do { do { do { old = (s32)arg1; } while (0); } while (0); } while (0); } while (0);
        add = 0x10;
        sum = old + add;
        do { do { arg1 = (s32 *)sum; } while (0); } while (0);
    }
    arg0[1] = temp_t1;
    arg0[2] = temp_t2;
    arg0[3] = temp_t3;
    arg0 = arg0 + 4;
    if ((u32)arg1 < arg2) goto __repair_rows;
}
