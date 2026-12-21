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
void ComposeMatrix(s32 arg0, s32 *arg1, s32 *arg2);

/**
 * Initializes up to 6 attached-part slots for an enemy: clears each part's flags,
 * zeroes its local matrix, composes it from the parent matrix, copies the enemy's
 * facing angle, links each part to its parent part (index 0xB), and stores the
 * parent-part pointer. Enemy id 14 uses a different starting slot.
 */
u8 initEnemyAttachedParts(struct ENEMY_WORK *pEm) {
    struct PARTS_W *pP_base;
    s32 *m0;
    struct PARTS_W *pP_ptr;
    s32 loop_cnt;

    loop_cnt = 6;
    pP_ptr = pEm->pSin_parts_ptr + 0x14;
    if (pEm->Id == 14) {
        pP_ptr = pEm->pSin_parts_ptr + 0x11;
    }
    do {
        *(u8 *)&pP_ptr->Free[0] = 0xFF;
        pP_ptr->Be_flg = 0;
        m0 = (s32 *)pP_ptr->pSuper;
        pP_ptr[1].Be_flg = 0;
        pP_ptr->M[0] = 0x1000;
        pP_ptr->M[1] = 0;
        pP_ptr->M[2] = 0x1000;
        pP_ptr->M[3] = 0;
        pP_ptr->M[4] = 0x1000;
        ComposeMatrix((s32)m0, pP_ptr->M, pP_ptr->Workm);
        pP_ptr->Rot_y = pEm->Cdir_y;
        pP_base = pEm->pSin_parts_ptr;
        pP_ptr->pSuper = (s32)&pP_base[0xB].Workm;
        pP_base += 0xB;
        pP_ptr->pOya_parts = (s32)pP_base;
        pP_ptr += 2;
        loop_cnt--;
    } while (loop_cnt != 0);
    pP_base = pEm->pSin_parts_ptr;
    pP_base[0xB].Timer0 = 0;
    return 0;
}
