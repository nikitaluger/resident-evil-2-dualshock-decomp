/* identical to func_80040C48 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct PARTS_W {
    s32 Be_flg;
    u8 pad1[0x28];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad2[0x3C];
    u8 *pSuper;
    u8 pad3[0x0E];
    s16 Timer3;
    u8 pad4[0x0C];
    u8 *pOya_parts;
    u8 pad5[0x14];
};
extern u8 D_800A6D37[];

void func_80040C20(u8 *pEm) {
    struct PARTS_W *pP_ptr;
    struct PARTS_W *pO;

    pP_ptr = (struct PARTS_W *)*(s32 *)(pEm + 0x198) + 0xB;
    pO = pP_ptr + 5;
    if (((pEm[8] & 1) != 0) && (pEm[8] < 10)) {
        pO = pP_ptr + 9;
    }
    if (pEm[8] == 14) {
        pO++;
    }
    pO->pSuper = (u8 *)&pP_ptr->pad1[0x44];
    pO->Be_flg = 0;
    pO->pOya_parts = (u8 *)&pP_ptr->Be_flg;
    pO->Pos_x = 0;
    pO->Pos_y = 0x96;
    pO->Pos_z = 0;
    if ((*(u16 *)(pEm + 0x10E) & 0xFFF) == 2) {
        D_800A6D37[0] |= 0x80;
        if ((pEm[8] == 8) || (pEm[8] == 10)) {
            D_800A6D37[0] = 3;
        }
    }
}
