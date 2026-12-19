/* identical to func_80040CF4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_80040CCC(u8 *pEm) {
    struct PARTS_W *pO;
    struct PARTS_W *pP_ptr;
    struct PARTS_W *pO2;

    pP_ptr = (struct PARTS_W *)*(s32 *)(pEm + 0x198);
    pO2 = pP_ptr + 0xB;
    pO = pP_ptr + 0x14;
    if (pEm[8] == 14) {
        pO = pP_ptr + 0x11;
    }
    pO->Be_flg = 1;
    pO->pSuper = (u8 *)&pO2->pad1[0x44];
    pO->Pos_x = 0x40;
    pO->Pos_y = 0x3C0;
    pO->pOya_parts = (u8 *)&pO2->Be_flg;
    pO->Pos_z = 0;
    pO->Timer3 = 0xFF;
    pO++;
    pO->Pos_x = 0x87;
    pO->Be_flg = 0;
    pO->pSuper = (u8 *)&pO2->pad1[0x44];
    pO->pOya_parts = (u8 *)&pO2->Be_flg;
    pO->Pos_y = 0x1C3;
    pO->Pos_z = 0;
}
