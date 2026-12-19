s16 getDirectionAngle(s16 arg0, s16 arg1, s16 arg2, s16 arg3);

s32 getTurnDirection(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir) {
    s16 Tgt_dir;
    u32 Ang_err;

    Tgt_dir = getDirectionAngle(*(s16 *)(pEm + 0x38), *(s16 *)(pEm + 0x40), (s16)Vec_x, (s16)Vec_z);
    Ang_err = (u16)(Add_dir + (Tgt_dir - *(u16 *)(pEm + 0x76))) & 0xFFF;
    if ((s32)Ang_err < Add_dir * 2) {
        return 0;
    }
    if (Ang_err > 0x800) {
        return -Add_dir;
    }
    return Add_dir;
}
