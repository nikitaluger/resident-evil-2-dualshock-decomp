struct PARTS_W {
    s32 Be_flg;
    u8 pad0[0x14];
    s32 M[9];
    u8 pad1[0xC];
    s32 Workm[9];
    u8 pad2[8];
    s32 pSuper;
    u8 pad3[6];
    s16 Rot_y;
    u8 pad4[4];
    s16 Timer0;
    u8 pad5[0xE];
    s32 pOya_parts;
    u8 Free[0x14];
};
struct ENEMY_WORK {
    u8 pad0[8];
    u8 Id;
    u8 pad1[0x6D];
    u16 Cdir_y;
    u8 pad2[0x120];
    struct PARTS_W *pSin_parts_ptr;
};
void CompM(s32 arg0, s32 *arg1, s32 *arg2);

/**
 * Initializes the player weapon's swinging sin-parts chain (6 paired parts) by resetting their
 * flags/matrices, linking them to part 11, and syncing rotation to the entity facing.
 */
u8 plResetWeaponSinParts(struct ENEMY_WORK *work) {
    struct PARTS_W *parts;
    s32 *superWorkm;
    struct PARTS_W *part;
    s32 count;

    count = 6;
    part = work->pSin_parts_ptr + 0x14;
    if (work->Id == 14) {
        part = work->pSin_parts_ptr + 0x11;
    }
    do {
        *(u8 *)&part->Free[0] = 0xFF;
        part->Be_flg = 0;
        superWorkm = (s32 *)part->pSuper;
        part[1].Be_flg = 0;
        part->M[0] = 0x1000;
        part->M[1] = 0;
        part->M[2] = 0x1000;
        part->M[3] = 0;
        part->M[4] = 0x1000;
        CompM((s32)superWorkm, part->M, part->Workm);
        part->Rot_y = work->Cdir_y;
        parts = work->pSin_parts_ptr;
        part->pSuper = (s32)&parts[0xB].Workm;
        parts += 0xB;
        part->pOya_parts = (s32)parts;
        part += 2;
        count--;
    } while (count != 0);
    parts = work->pSin_parts_ptr;
    parts[0xB].Timer0 = 0;
    return 0;
}
