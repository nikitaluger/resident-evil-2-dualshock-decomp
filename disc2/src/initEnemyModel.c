/* identical to initEnemyModel in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern u8 gGpuWork[];
extern u32 D_800D49E4;

u32 loadEnemyModelData(u32 arg0, u32 *arg1);
void loadTimImage(u32 *arg0);
void taskSleep(s32 arg0);
s32 copyWords16(u32 *arg0, u32 *arg1, s32 arg2);
u32 setTmdTexture(s32 arg0, u32 *arg1, u8 arg2, u8 arg3);
s32 checkBitFlag(s32 arg0, s32 arg1);

/**
 * Loads an enemy's model resources into the given memory block: resolves the zombie variant from the
 * ID and the global model flags, then fills the enemy work with pointers to its SA, sequence, kanji
 * and TMD data, copying TMD data when the model type asks for it. Returns the address just past the
 * loaded model data.
 */
u32 initEnemyModel(u32 Id, ENEMY_WORK *pEm, u32 Mem_top) {
    GLOBAL *pG = (GLOBAL *)gGpuWork;
    u32 emId;
    u32 *tmdHead;
    u32 tmdEnd;
    u32 tmdAddr;
    s32 emType;
    s32 seqShift;
    s32 *chunkOffset;
    s32 tmdSize;

    emId = pEm->Id;

    if (emId >= 0x50 && emId <= 0x5A) {
        if ((emId & 1) != 0) {
            if (checkBitFlag((s32)&D_800D49E4, 6)) {
                emId = 0x59;
            }
        } else {
            s32 *pZap;
            pZap = (s32 *)&D_800D49E4;
            if (checkBitFlag((s32)pZap, 5)) {
                emId = 0x58;
            }
            if (checkBitFlag((s32)pZap, 0xF)) {
                emId = 0x5A;
            }
        }
    }
    emType = emId - 0x10;

    loadEnemyModelData((emType << 2) | 2, (u32 *)Mem_top);
    pEm->Clut = pG->Cclut;
    pEm->Tpage = pG->Ctpage;
    loadTimImage((u32 *)Mem_top);
    taskSleep(1);

    tmdAddr = loadEnemyModelData((emType << 2) | 3, (u32 *)Mem_top);

    chunkOffset = (s32 *)(Mem_top + *(s32 *)Mem_top);
    pEm->pSa_dat = (u32 *)(Mem_top + chunkOffset[0]);
    pEm->pSeq_t_ptr = (u32 *)(Mem_top + chunkOffset[1]);
    pEm->pKan_t_ptr = (u32 *)(Mem_top + chunkOffset[2]);
    pEm->pSub0_seq_t_ptr = (u32 *)(Mem_top + chunkOffset[3]);
    pEm->pSub0_kan_t_ptr = (u32 *)(Mem_top + chunkOffset[4]);
    pEm->pSub1_seq_t_ptr = (u32 *)(Mem_top + chunkOffset[5]);
    pEm->pSub1_kan_t_ptr = (u32 *)(Mem_top + chunkOffset[6]);
    pEm->pTmd = (u32 *)(Mem_top + chunkOffset[7]);
    pEm->Poly_rgb = 0x808080;

    tmdSize = tmdAddr - chunkOffset[7];

    if (pEm->Model_type & 0x80) {
        copyWords16((u32 *)(Mem_top + chunkOffset[3]), (u32 *)(Mem_top + chunkOffset[7]), tmdSize);
        pEm->pTmd = (u32 *)(Mem_top + chunkOffset[3]);
    }

    if (pEm->Model_type & 0x40) {
        copyWords16((u32 *)(Mem_top + chunkOffset[1]), (u32 *)(Mem_top + chunkOffset[3]), tmdAddr - chunkOffset[3]);
        seqShift = (chunkOffset[3] - chunkOffset[1]) >> 2;
        pEm->pTmd -= seqShift;
        pEm->pSub0_seq_t_ptr -= seqShift;
        pEm->pSub0_kan_t_ptr -= seqShift;
        pEm->pSub1_seq_t_ptr -= seqShift;
        pEm->pSub1_kan_t_ptr -= seqShift;
        pEm->pSeq_t_ptr = pG->pSeq_t_ptr;
        pEm->pKan_t_ptr = pG->pKan_t_ptr;
    }

    tmdEnd = setTmdTexture(0, pEm->pTmd, pEm->Tpage, pEm->Clut);
    tmdHead = pEm->pTmd;
    pEm->pTmd = tmdHead + 3;
    pEm->pTmd2 = tmdHead + 10;

    tmdEnd = ((tmdEnd >> 2) << 2) - 0xC;
    return (u32)pEm->pTmd + tmdEnd;
}
