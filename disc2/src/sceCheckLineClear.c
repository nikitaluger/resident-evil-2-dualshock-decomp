/* identical to func_8005922C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gMotionWork[];
s32 scaCheckLine(s32 *arg0, s32 *arg1, u16 arg2, u8 arg3);

/**
 * SCE command that tests whether the collision line between two actors is clear and returns true when
 * scaCheckLine finds no hit.
 */
u32 sceCheckLineClear(u8 *pSce) {
    u8 *pData;
    u8 **ppActor1;
    u8 **ppActor2;
    s32 pos1[3];
    s32 pos2[3];
    u32 hit;

    pData = *(u8 **)(pSce + 0x1C);
    ppActor1 = &gMotionWork[pData[1]];
    ppActor2 = &gMotionWork[pData[2]];
    pos1[0] = *(s32 *)(*ppActor1 + 0x38);
    pos1[1] = *(s32 *)(*ppActor1 + 0x3C);
    pos1[2] = *(s32 *)(*ppActor1 + 0x40);
    pos2[0] = *(s32 *)(*ppActor2 + 0x38);
    pos2[1] = *(s32 *)(*ppActor2 + 0x3C);
    pos2[2] = *(s32 *)(*ppActor2 + 0x40);
    *(u8 **)(pSce + 0x1C) = *(u8 **)(pSce + 0x1C) + 6;
    hit = scaCheckLine(pos1, pos2, *(u16 *)(pData + 4), pData[3]);
    return hit == 0;
}
