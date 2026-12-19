/* identical to func_80015558 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef union {
    u16 l;
    struct { u8 low; u8 h; } hi;
} WORK_LH;
s16 func_800154AC(s16 arg0, s16 arg1, s16 arg2, s16 arg3);

void func_80015558(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir) {
    register s16 Dir;
    u16 Sa;
    u32 shifted_step;
    s32 recovered_step;

    Dir = func_800154AC(*(s16 *)(pEm + 0x38), *(s16 *)(pEm + 0x40), (s16)Vec_x, (s16)Vec_z);
    shifted_step = (u32)Add_dir << 16;
    recovered_step = (s32)shifted_step >> 16;
    if ((s8)((WORK_LH){ shifted_step >> 16 }).hi.h < 0) {
        Add_dir = -recovered_step;
        Dir = (Dir + 0x800) & 0xFFF;
    }
    Sa = Add_dir + (Dir - *(u16 *)(pEm + 0x76));
    if ((Sa & 0xFFF) < Add_dir * 2) {
        *(u16 *)(pEm + 0x76) = Dir;
    } else {
        *(u16 *)(pEm + 0x76) -= Add_dir;
        if ((Sa & 0xFFF) < 0x801) {
            *(u16 *)(pEm + 0x76) = *(u16 *)(pEm + 0x76) + (Add_dir + Add_dir);
        }
    }
}
