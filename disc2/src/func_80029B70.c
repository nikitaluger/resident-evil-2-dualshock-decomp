/* identical to func_80029B70 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80029B70(void *arg0_in, void *arg1, void *arg2, s32 arg3) {
    void * arg0;
    s16 *pB;
    s32 comp;
    s32 dx;
    s32 dy;
    s32 dz;
    /*__repair_chain_scope*/do { dx = arg3;
    arg0 = arg0_in; } while (0);
    arg0_in = 0;

    pB = arg1;
    *(u32 *) arg0 &= 0x0FFF0FFF;
    *(u16 *) ((u8 *) arg0 + 4) &= 0xFFF;
    /*__repair_chain_scope*/{ comp = 0x1000 - dx; }
    gte_lddp(comp);
    gte_ldsv(arg0);
    dx = *(s16 *) pB - *(s16 *) arg0 + 0x800;
    dy = *(s16 *) ((u8 *) pB + 2) - *(s16 *) ((u8 *) arg0 + 2) + 0x800;
    dz = *(s16 *) ((u8 *) pB + 4) - *(s16 *) ((u8 *) arg0 + 4) + 0x800;
    if ((u32) dx >= 0x1001U) {
        s32 temp;
        s32 temp2;
        temp = *(s16 *) pB;
        if (dx & 0x8000) {
            temp2 = temp + 0x1000;
        } else {
            temp2 = temp - 0x1000;
        }
        *(s16 *) pB = temp2;
    }
    if ((u32) dy >= 0x1001U) {
        s32 temp;
        s32 temp2;
        temp = *(s16 *) ((u8 *) pB + 2);
        if (dy & 0x8000) {
            temp2 = temp + 0x1000;
        } else {
            temp2 = temp - 0x1000;
        }
        *(s16 *) ((u8 *) pB + 2) = temp2;
    }
    if ((u32) dz >= 0x1001U) {
        s32 temp;
        s32 temp2;
        temp = *(s16 *) ((u8 *) pB + 4);
        if (dz & 0x8000) {
            temp2 = temp + 0x1000;
        } else {
            temp2 = temp - 0x1000;
        }
        *(s16 *) ((u8 *) pB + 4) = temp2;
    }
    gte_gpf12_b();
    gte_lddp(arg3);
    gte_ldsv(pB);
    gte_gpl12();
    gte_stsv(arg2);
}
