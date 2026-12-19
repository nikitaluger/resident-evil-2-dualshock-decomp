/* identical to func_80077600 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern struct SVECTOR D_800C3BD8;
void func_8007733C(s16 arg0, struct SVECTOR *arg1, struct SVECTOR *arg2);

void func_800775B8(u8 *pEm) {
    register struct SVECTOR *pSvec;
    s32 Tmp;

    pSvec = &D_800C3BD8;
    Tmp = (s32)((u32)*(u16 *)(pEm + 0x90) * 0xB3) >> 7;
    D_800C3BD8.vz = 0;
    pSvec->vx = Tmp;
    func_8007733C(*(s16 *)(pEm + 0x76), pSvec, pSvec);
    *(s16 *)(pEm + 0x15C) = pSvec->vx + *(s32 *)(pEm + 0x38);
    *(s16 *)(pEm + 0x160) = D_800C3BD8.vz + *(s32 *)(pEm + 0x40);
}
