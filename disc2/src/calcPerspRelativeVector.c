/* identical to func_80029B70 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void calcPerspRelativeVector(void *basePos_in, void *targetPtr, void *out, s32 ldp) {
    void *posPtr;
    s16 *target;
    s32 ldpComp;
    s32 diffX;
    s32 diffY;
    s32 diffZ;
    /*__repair_chain_scope*/do { diffX = ldp;
    posPtr = basePos_in; } while (0);
    basePos_in = 0;

    target = targetPtr;
    *(u32 *) posPtr &= 0x0FFF0FFF;
    *(u16 *) ((u8 *) posPtr + 4) &= 0xFFF;
    /*__repair_chain_scope*/{ ldpComp = 0x1000 - diffX; }
    gte_lddp(ldpComp);
    gte_ldsv(posPtr);
    diffX = *(s16 *) target - *(s16 *) posPtr + 0x800;
    diffY = *(s16 *) ((u8 *) target + 2) - *(s16 *) ((u8 *) posPtr + 2) + 0x800;
    diffZ = *(s16 *) ((u8 *) target + 4) - *(s16 *) ((u8 *) posPtr + 4) + 0x800;
    if ((u32) diffX >= 0x1001U) {
        s32 temp;
        s32 temp2;
        temp = *(s16 *) target;
        if (diffX & 0x8000) {
            temp2 = temp + 0x1000;
        } else {
            temp2 = temp - 0x1000;
        }
        *(s16 *) target = temp2;
    }
    if ((u32) diffY >= 0x1001U) {
        s32 temp;
        s32 temp2;
        temp = *(s16 *) ((u8 *) target + 2);
        if (diffY & 0x8000) {
            temp2 = temp + 0x1000;
        } else {
            temp2 = temp - 0x1000;
        }
        *(s16 *) ((u8 *) target + 2) = temp2;
    }
    if ((u32) diffZ >= 0x1001U) {
        s32 temp;
        s32 temp2;
        temp = *(s16 *) ((u8 *) target + 4);
        if (diffZ & 0x8000) {
            temp2 = temp + 0x1000;
        } else {
            temp2 = temp - 0x1000;
        }
        *(s16 *) ((u8 *) target + 4) = temp2;
    }
    gte_gpf12_b();
    gte_lddp(ldp);
    gte_ldsv(target);
    gte_gpl12();
    gte_stsv(out);
}
