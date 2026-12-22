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

extern u8 gGame[];
extern u32 gEnemyModelVariantFlags;

u32 loadEnemyModelData(u32 arg0, u32 *arg1);
void Mapping_tim(u32 *arg0);
void TaskSleep(s32 arg0);
s32 copyMem16(u32 *arg0, u32 *arg1, s32 arg2);
u32 Mapping_tmd(s32 arg0, u32 *arg1, u8 arg2, u8 arg3);
s32 isEventFlagSet(s32 arg0, s32 arg1);

/**
 * Loads an enemy's TIM/TMD and animation/motion table data into work memory, resolves zapping
 * variants, and returns the end address of the loaded model.
 */
u32 loadEnemyModel(u32 Id, ENEMY_WORK *pEm, u32 Mem_top) {
    GLOBAL *pG = (GLOBAL *)gGame;
    u32 resolvedId;
    u32 *tmdHead;
    u32 tmdEnd;
    u32 tmdMemEnd;
    s32 modelIndex;
    s32 shiftWords;
    s32 *offsets;
    s32 tmdSize;

    resolvedId = pEm->Id;

    if (resolvedId >= 0x50 && resolvedId <= 0x5A) {
        if ((resolvedId & 1) != 0) {
            if (isEventFlagSet((s32)&gEnemyModelVariantFlags, 6)) {
                resolvedId = 0x59;
            }
        } else {
            s32 *pZap;
            pZap = (s32 *)&gEnemyModelVariantFlags;
            if (isEventFlagSet((s32)pZap, 5)) {
                resolvedId = 0x58;
            }
            if (isEventFlagSet((s32)pZap, 0xF)) {
                resolvedId = 0x5A;
            }
        }
    }
    modelIndex = resolvedId - 0x10;

    loadEnemyModelData((modelIndex << 2) | 2, (u32 *)Mem_top);
    pEm->Clut = pG->Cclut;
    pEm->Tpage = pG->Ctpage;
    Mapping_tim((u32 *)Mem_top);
    TaskSleep(1);

    tmdMemEnd = loadEnemyModelData((modelIndex << 2) | 3, (u32 *)Mem_top);

    offsets = (s32 *)(Mem_top + *(s32 *)Mem_top);
    pEm->pSa_dat = (u32 *)(Mem_top + offsets[0]);
    pEm->pSeq_t_ptr = (u32 *)(Mem_top + offsets[1]);
    pEm->pKan_t_ptr = (u32 *)(Mem_top + offsets[2]);
    pEm->pSub0_seq_t_ptr = (u32 *)(Mem_top + offsets[3]);
    pEm->pSub0_kan_t_ptr = (u32 *)(Mem_top + offsets[4]);
    pEm->pSub1_seq_t_ptr = (u32 *)(Mem_top + offsets[5]);
    pEm->pSub1_kan_t_ptr = (u32 *)(Mem_top + offsets[6]);
    pEm->pTmd = (u32 *)(Mem_top + offsets[7]);
    pEm->Poly_rgb = 0x808080;

    tmdSize = tmdMemEnd - offsets[7];

    if (pEm->Model_type & 0x80) {
        copyMem16((u32 *)(Mem_top + offsets[3]), (u32 *)(Mem_top + offsets[7]), tmdSize);
        pEm->pTmd = (u32 *)(Mem_top + offsets[3]);
    }

    if (pEm->Model_type & 0x40) {
        copyMem16((u32 *)(Mem_top + offsets[1]), (u32 *)(Mem_top + offsets[3]), tmdMemEnd - offsets[3]);
        shiftWords = (offsets[3] - offsets[1]) >> 2;
        pEm->pTmd -= shiftWords;
        pEm->pSub0_seq_t_ptr -= shiftWords;
        pEm->pSub0_kan_t_ptr -= shiftWords;
        pEm->pSub1_seq_t_ptr -= shiftWords;
        pEm->pSub1_kan_t_ptr -= shiftWords;
        pEm->pSeq_t_ptr = pG->pSeq_t_ptr;
        pEm->pKan_t_ptr = pG->pKan_t_ptr;
    }

    tmdEnd = Mapping_tmd(0, pEm->pTmd, pEm->Tpage, pEm->Clut);
    tmdHead = pEm->pTmd;
    pEm->pTmd = tmdHead + 3;
    pEm->pTmd2 = tmdHead + 10;

    tmdEnd = ((tmdEnd >> 2) << 2) - 0xC;
    return (u32)pEm->pTmd + tmdEnd;
}
