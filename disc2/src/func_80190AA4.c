#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
s32 func_8008D2AC();
extern s32 D_800CE2EC;
extern s32 D_800CFB2C[];
extern s32 D_800CFBB0;
extern s8 D_800CFBAE[];
extern s32 D_800CFBE8;
extern s32 D_800CFBF0;
extern void *D_800CFD64;
extern void *D_800CFDD0;
extern u8 func_801938A4;

void func_80190AA4(void) {
    register s8 *pEm;
    register s8 **ppEm;
    s32 *endp;
    s32 mask;

    if ((D_800CFB2C[0] & 4) != 0) {
        ppEm = (s8 **)((s8 *)&D_800CFB2C[0] + 0x2A4);
        if ((s8 *)D_800CE2EC != (s8 *)ppEm) {
            mask = 0x80000;
            endp = (s32 *)((s8 *)D_800CFB2C - 0x1840);
            do {
                pEm = *ppEm;
                if ((M2C_FIELD(pEm, s32 *, 0) & 1) != 0) {
                    M2C_FIELD(pEm, s32 *, 0) |= mask;
                }
                ppEm++;
            } while (ppEm != (s8 **)*endp);
        }
        (*(s32 *)((s8 *)D_800CFBAE + 0x2)) |= 0x80000;
        return;
    }
    ppEm = (s8 **)((s8 *)&D_800CFB2C[0] + 0x2A4);
    if ((s8 *)D_800CE2EC != (s8 *)ppEm) {
        do {
            pEm = *ppEm;
            if ((M2C_FIELD(pEm, s32 *, 0) & 1) != 0) {
                if ((M2C_FIELD(pEm, u16 *, 0x10E) & 0xC400) != 0) {
                    M2C_FIELD(pEm, s32 *, 0) |= 0x80000;
                } else if ((func_801938A4 & 1) == 0) {
                    if (func_8008D2AC((D_800CFBE8 - M2C_FIELD(pEm, s32 *, 0x38)) * (D_800CFBE8 - M2C_FIELD(pEm, s32 *, 0x38)) + (D_800CFBF0 - M2C_FIELD(pEm, s32 *, 0x40)) * (D_800CFBF0 - M2C_FIELD(pEm, s32 *, 0x40))) < 0x1C21) {
                        goto near_set;
                    }
                    if (M2C_FIELD(pEm, u8 *, 8) != 41) {
                        M2C_FIELD(pEm, s32 *, 0) |= 0x80000;
                    }
                } else {
                    if (func_8008D2AC((M2C_FIELD(D_800CFDD0, s32 *, 0x38) - M2C_FIELD(pEm, s32 *, 0x38)) * (M2C_FIELD(D_800CFDD0, s32 *, 0x38) - M2C_FIELD(pEm, s32 *, 0x38)) + (M2C_FIELD(D_800CFDD0, s32 *, 0x40) - M2C_FIELD(pEm, s32 *, 0x40)) * (M2C_FIELD(D_800CFDD0, s32 *, 0x40) - M2C_FIELD(pEm, s32 *, 0x40))) >= 0x1C21) {
                        if (M2C_FIELD(pEm, u8 *, 8) != 41) {
                            M2C_FIELD(pEm, s32 *, 0) |= 0x80000;
                        }
                    } else {
near_set:
                        M2C_FIELD(pEm, s32 *, 0) |= 8;
                    }
                }
            }
            ppEm++;
        } while (ppEm != (s8 **)D_800CE2EC);
    }
    if ((func_801938A4 & 1) == 0) {
        *(s32 *)D_800CFD64 &= 0xFFF7FFFF;
        *(s32 *)D_800CFD64 |= 8;
        return;
    }
    *M2C_FIELD(D_800CFDD0, s32 **, 0x1B4) &= 0xFFF7FFFF;
    *M2C_FIELD(D_800CFDD0, s32 **, 0x1B4) |= 8;
    (*(s32 *)((s8 *)D_800CFBAE + 0x2)) |= 0x80000;
    M2C_FIELD(D_800CFDD0, s32 *, 0) &= 0xFFF7FFFF;
}
