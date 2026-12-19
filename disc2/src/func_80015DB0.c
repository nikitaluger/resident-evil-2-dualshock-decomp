/* identical to func_80015DB0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800CE2E8;

void func_80015DB0(u8 *pSv, u32 R_flg, u8 *Kan, u8 *Seq) {
    u8 *pEm;
    u32 *pSeq_ptr;
    u32 no;
    u32 f_num;
    u32 Rec_hi;
    u8 *Bone_adr;

    pEm = D_800CE2E8;
    pSeq_ptr = (u32 *)Seq + pEm[0x14C];
    f_num = *pSeq_ptr & 0xFFFF;
    if (R_flg != 0) {
        pSeq_ptr = (u32 *)(Seq + (*pSeq_ptr >> 0x10)) + (s32)(f_num - pEm[0x14D] - 1);
    } else {
        pSeq_ptr = (u32 *)(Seq + (*pSeq_ptr >> 0x10)) + pEm[0x14D];
    }
    Bone_adr = Kan + *(u16 *)(Kan + 2);
    Rec_hi = *(u16 *)(Kan + 6);
    while ((*pSeq_ptr & 0x8000) != 0) {
        pSeq_ptr++;
    }
    Bone_adr += (Rec_hi >> 2) * (*pSeq_ptr & 0xFFF) * 4;
    *(u16 *)(pSv + 0) = *(u16 *)(Bone_adr + 6);
    *(s16 *)(pSv + 2) = (s16)*(s32 *)(Bone_adr + 8);
    *(u16 *)(pSv + 4) = *(u16 *)(Bone_adr + 10);
}
