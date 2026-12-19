/* identical to func_80015E7C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80015E7C(u8 *pEm, u8 *Kan, u8 *Seq, u32 R_flg) {
    u32 *pSeq_t_ptr;
    u32 *pSeq_ptr;
    u32 f_num;
    s16 Spd_x;
    s16 Spd_y;
    s16 Spd_z;
    u32 Ws;
    u32 *pData_ptr;

    pSeq_t_ptr = (u32 *)Seq;
    pSeq_ptr = pSeq_t_ptr + pEm[0x14C];
    f_num = *pSeq_ptr & 0xFFFF;
    if (R_flg != 0) {
        pSeq_ptr = (u32 *)((u32)pSeq_t_ptr + (*pSeq_ptr >> 0x10)) + (s32)(f_num - pEm[0x14D] - 1);
    } else {
        pSeq_ptr = (u32 *)((u32)pSeq_t_ptr + (*pSeq_ptr >> 0x10)) + pEm[0x14D];
    }
    pData_ptr = (u32 *)(Kan + ((u16 *)Kan)[1]);
    Ws = ((u32 *)Kan)[1] >> 0x12;
    pData_ptr += Ws * (*pSeq_ptr & 0xFFF);
    Spd_x = ((s16 *)pData_ptr)[3];
    Spd_y = pData_ptr[2];
    Spd_z = pData_ptr[2] >> 0x10;
    if (pEm[0x14D] == 0) {
        *(s32 *)(pEm + 0x20C) = 0;
        *(s16 *)(pEm + 0x210) = 0;
        if (R_flg != 0) {
            *(s16 *)(pEm + 0x20C) = Spd_x;
            *(s16 *)(pEm + 0x20E) = Spd_y;
            *(s16 *)(pEm + 0x210) = Spd_z;
            pSeq_ptr = pSeq_t_ptr + pEm[0x14C];
            pSeq_ptr = (u32 *)((u32)pSeq_t_ptr + (*pSeq_ptr >> 0x10));
            pData_ptr = (u32 *)(Kan + ((u16 *)Kan)[1]);
            pData_ptr += Ws * (*pSeq_ptr & 0xFFF);
            *(s16 *)(pEm + 0x20C) += pData_ptr[1] >> 0x10;
            *(s16 *)(pEm + 0x20E) += pData_ptr[2];
            *(s16 *)(pEm + 0x210) += pData_ptr[2] >> 0x10;
        }
    }
    *(s16 *)(pEm + 0x144) = Spd_x - *(s16 *)(pEm + 0x20C);
    *(s16 *)(pEm + 0x146) = Spd_y - *(s16 *)(pEm + 0x20E);
    *(s16 *)(pEm + 0x148) = Spd_z - *(s16 *)(pEm + 0x210);
    *(s32 *)(pEm + 0x20C) = Spd_x | (Spd_y << 0x10);
    *(s16 *)(pEm + 0x210) = Spd_z;
}
