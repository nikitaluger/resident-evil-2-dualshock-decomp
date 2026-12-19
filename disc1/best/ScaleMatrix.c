s32 *func_8008DC04(s32 *arg0, u32 *arg1) {
    s32 w;
    s32 w_own;
    u32 m0;
    u32 m1;
    u32 m2;
    u32 lo;
    u32 hi;
    s32 temp;

    do { temp = arg0[0]; w_own = temp; } while (0);
    m0 = arg1[0];
    lo = (u32) ((s32) (((u32) ((w_own & 0xFFFF) << 0x10) >> 0x10)) * m0);
    m1 = arg1[1];
    hi = (u32) ((s32) ((u32) (w_own >> 0x10) * m1));
    m2 = arg1[2];
    w = arg0[1];
    lo = (u32) (((s32) lo >> 0xC) & 0xFFFF) | ((u32) (((s32) hi >> 0xC) << 0x10));
    do { arg0[0] = (s32) lo; } while (0);
    w &= 0xFFFF;
     lo = (u32) ((s32) (((u32) ((w) << 0x10) >> 0x10)) * m2); 
    w = arg0[2];
    hi = (u32) ((s32) ((u32) (w >> 0x10) * (arg1[0])));
    lo = (u32) (((s32) lo >> 0xC) & 0xFFFF) | ((u32) (((s32) hi >> 0xC) << 0x10));
    do { arg0[1] = (s32) lo; } while (0);
    do { hi = (u32) ((s32) ((u32) (w >> 0x10) * m2)); } while (0);
    lo = (u32) ((s32) (((u32) ((w & 0xFFFF) << 0x10) >> 0x10)) * m1);
    w = arg0[3];
    do { do { lo = (u32) (((s32) lo >> 0xC) & 0xFFFF) | ((u32) (((s32) hi >> 0xC) << 0x10));
    do { arg0[2] = (s32) lo; } while (0);
    lo = (u32) ((s32) (((u32) ((w & 0xFFFF) << 0x10) >> 0x10)) * m0);
    w = arg0[4];
    lo = (u32) (((s32) lo >> 0xC) & 0xFFFF) | ((u32) (((s32) hi >> 0xC) << 0x10));
    hi = (u32) ((s32) ((u32) (w >> 0x10) * m1));
    do { arg0[3] = (s32) lo; } while (0); } while (0); } while (0);
    return arg0;
    do { arg0[4] = (s32) ((s32) ((u32) (((w & 0xFFFF) << 0x10) >> 0x10) * m2) >> 0xC); } while (0);
}
