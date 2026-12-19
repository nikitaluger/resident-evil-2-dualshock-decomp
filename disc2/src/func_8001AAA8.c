/* identical to func_8001AAA8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct tagENEMY_WORK ENEMY_WORK;

struct tagENEMY_WORK {
    u8 pad00[8];
    u8 Id;
    u8 pad09[0xB];
    u32 *pTmd;
    u8 pad18[4];
    u32 *pTmd2;
    u8 pad20[0x5C];
    u32 Poly_rgb;
    u8 pad80[0x84];
    u8 Tpage;
    u8 Clut;
    u8 pad106[2];
    u32 *pKan_t_ptr;
    u8 pad10C[0x70];
    u32 *pSeq_t_ptr;
    u32 *pSub0_kan_t_ptr;
    u32 *pSub0_seq_t_ptr;
    u32 *pSub1_kan_t_ptr;
    u32 *pSub1_seq_t_ptr;
    u8 pad190[0x2C];
    u32 *pSa_dat;
    u8 pad1C0[0xF];
    u8 Model_type;
};

typedef struct tagGLOBAL {
    u8 pad0000[0x3A08];
    u8 Ctpage;
    u8 Cclut;
    u8 pad3A0A[0x10E];
    u32 *pKan_t_ptr;
    u8 pad3B1C[0x70];
    u32 *pSeq_t_ptr;
} GLOBAL;

extern u8 D_800CC1A0[];
extern u32 D_800D49E4;

u32 func_8001B934(u32 arg0, u32 *arg1);
void func_800769F8(u32 *arg0);
void func_80031FB0(s32 arg0);
s32 func_80010778(u32 *arg0, u32 *arg1, s32 arg2);
u32 func_80076B18(s32 arg0, u32 *arg1, u8 arg2, u8 arg3);
s32 func_80077318(s32 arg0, s32 arg1);

u32 func_8001AAA8(u32 Id, ENEMY_WORK *pEm, u32 Mem_top) {
    GLOBAL *pG = (GLOBAL *)D_800CC1A0;
    u32 nEm;
    u32 *Head;
    u32 End;
    u32 Tmdmem;
    s32 Zensin;
    s32 Shift;
    s32 *Chg_id;
    s32 Tmd_size;

    nEm = pEm->Id;

    if (nEm >= 0x50 && nEm <= 0x5A) {
        if ((nEm & 1) != 0) {
            if (func_80077318((s32)&D_800D49E4, 6)) {
                nEm = 0x59;
            }
        } else {
            s32 *pZap;
            pZap = (s32 *)&D_800D49E4;
            if (func_80077318((s32)pZap, 5)) {
                nEm = 0x58;
            }
            if (func_80077318((s32)pZap, 0xF)) {
                nEm = 0x5A;
            }
        }
    }
    Zensin = nEm - 0x10;

    func_8001B934((Zensin << 2) | 2, (u32 *)Mem_top);
    pEm->Clut = pG->Cclut;
    pEm->Tpage = pG->Ctpage;
    func_800769F8((u32 *)Mem_top);
    func_80031FB0(1);

    Tmdmem = func_8001B934((Zensin << 2) | 3, (u32 *)Mem_top);

    Chg_id = (s32 *)(Mem_top + *(s32 *)Mem_top);
    pEm->pSa_dat = (u32 *)(Mem_top + Chg_id[0]);
    pEm->pSeq_t_ptr = (u32 *)(Mem_top + Chg_id[1]);
    pEm->pKan_t_ptr = (u32 *)(Mem_top + Chg_id[2]);
    pEm->pSub0_seq_t_ptr = (u32 *)(Mem_top + Chg_id[3]);
    pEm->pSub0_kan_t_ptr = (u32 *)(Mem_top + Chg_id[4]);
    pEm->pSub1_seq_t_ptr = (u32 *)(Mem_top + Chg_id[5]);
    pEm->pSub1_kan_t_ptr = (u32 *)(Mem_top + Chg_id[6]);
    pEm->pTmd = (u32 *)(Mem_top + Chg_id[7]);
    pEm->Poly_rgb = 0x808080;

    Tmd_size = Tmdmem - Chg_id[7];

    if (pEm->Model_type & 0x80) {
        func_80010778((u32 *)(Mem_top + Chg_id[3]), (u32 *)(Mem_top + Chg_id[7]), Tmd_size);
        pEm->pTmd = (u32 *)(Mem_top + Chg_id[3]);
    }

    if (pEm->Model_type & 0x40) {
        func_80010778((u32 *)(Mem_top + Chg_id[1]), (u32 *)(Mem_top + Chg_id[3]), Tmdmem - Chg_id[3]);
        Shift = (Chg_id[3] - Chg_id[1]) >> 2;
        pEm->pTmd -= Shift;
        pEm->pSub0_seq_t_ptr -= Shift;
        pEm->pSub0_kan_t_ptr -= Shift;
        pEm->pSub1_seq_t_ptr -= Shift;
        pEm->pSub1_kan_t_ptr -= Shift;
        pEm->pSeq_t_ptr = pG->pSeq_t_ptr;
        pEm->pKan_t_ptr = pG->pKan_t_ptr;
    }

    End = func_80076B18(0, pEm->pTmd, pEm->Tpage, pEm->Clut);
    Head = pEm->pTmd;
    pEm->pTmd = Head + 3;
    pEm->pTmd2 = Head + 10;

    End = ((End >> 2) << 2) - 0xC;
    return (u32)pEm->pTmd + End;
}
