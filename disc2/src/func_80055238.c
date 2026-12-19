/* identical to func_80055260 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 X;
    s32 Y;
    s32 Z;
    u16 W;
    u16 D;
    s16 Ofs_x;
    s16 Ofs_z;
    s16 Ofs_y;
    u16 At_w;
    u16 At_d;
    u16 At_h;
    s16 Atw_x;
    s16 Atw_z;
} AT_DATA;

typedef struct {
    s32 Be_flg;
    u8 pad[0xA8];
} PARTS_W;

typedef struct {
    s32 Be_flg;
    u8 pad04[4];
    u8 Id;
    u8 pad09[7];
    s32 Attribute;
    u8 pad14[0x24];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad44[0x30];
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    u8 pad7A[6];
    void *pSuper;
    AT_DATA Atd[4];
    u8 Tpage;
    u8 Clut;
    u8 nFloor;
    u8 Parts_num;
    void *pKan_t_ptr;
    s16 Water;
    u16 Type;
    u8 pad110[0x3C];
    PARTS_W Parts;
} OBJ_MODEL_WORK;

typedef struct {
    u8 Opcode;
    u8 Om_no;
    u8 Id;
    u8 Cc_ctr;
    u8 Cc_wait;
    u8 Cc_num;
    u8 nFloor;
    u8 Super;
    u16 Type;
    u16 Be_flg;
    s16 Attribute;
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    s16 Ofs_x;
    s16 Ofs_y;
    s16 Ofs_z;
    s16 At_w;
    s16 At_h;
    s16 At_d;
} OBJ_MODEL_SET;

typedef struct {
    u8 pad0[0x213C];
    void *f213C;
    u8 pad2140[0x18F4];
    u8 f3A34[8];
    u8 pad3A3C[0x1F0];
    s32 *tbl_3C2C[64];
    u8 pad3D2C[0x410];
    OBJ_MODEL_WORK Ob_model[4];
} GAME;

typedef struct {
    u8 pad0[0x1C];
    OBJ_MODEL_SET *Data;
} SCE;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[0x44];
    OBJ_MODEL_WORK *pOm;
} OM_LOCK;

void func_8003572C(s32 arg0, s32 arg1);
void func_80036E4C(OBJ_MODEL_WORK *pOm);
void func_8008E1AC(void *arg0, void *arg1);
void func_8002CEB0(void *arg0, void *arg1, void *arg2);
extern GAME D_800CC1A0[];
extern OBJ_MODEL_WORK *D_800D41DC[];
extern u8 D_8009DB00[];
extern u8 D_800D74EA[];

s32 func_80055238(SCE *pSce) {
    OBJ_MODEL_WORK *pOm;
    GAME *pG = &D_800CC1A0[0];
    u32 Om_no;
    u32 Sup_mode;
    u8 Sup_flg;
    s32 *pTmd;
    OBJ_MODEL_SET *pData;
    s32 Work_a;
    s32 Work_b;
    s32 Work_d;
    s32 Pos_z;
    OM_LOCK *pCc;
    s32 loaded;

    pData = pSce->Data;
    Work_a = pData->Id;
    Work_b = pData->nFloor;
    Om_no = pData->Om_no;
    Work_d = pData->Type;
    pOm = &pG->Ob_model[Om_no];
    pOm->Id = Work_a;
    pOm->nFloor = Work_b;
    pOm->Type = Work_d;
    Sup_flg = pData->Super;
    if (pOm->Be_flg) {
        pOm->Be_flg = 0;
    } else {
        pOm->Be_flg = (s16)(pData->Be_flg | 1);
    }
    if (D_800D41DC[0] < pOm + 1) {
        D_800D41DC[0] = pOm + 1;
    }
    Work_a = pData->Attribute;
    Work_b = pData->Pos_x;
    Work_d = pData->Pos_y;
    Pos_z = pData->Pos_z;
    pOm->Attribute = Work_a;
    pOm->Pos_x = Work_b;
    pOm->Pos_y = Work_d;
    pOm->Pos_z = Pos_z;
    if (Work_a & 0x20) {
        pOm->Be_flg &= ~1;
    }
    Work_a = pData->Cdir_x;
    Work_b = pData->Cdir_y;
    Work_d = pData->Cdir_z;
    do { pOm->Cdir_x = Work_a;
    pOm->Cdir_y = Work_b;
    pOm->Cdir_z = Work_d;
    Work_a = pData->Ofs_x;
    Work_b = pData->Ofs_y;
    Work_d = pData->Ofs_z;
    Pos_z = 1;
    pOm->Atd[0].Ofs_x = Work_a;
    pOm->Atd[0].Ofs_y = Work_b;
    pOm->Atd[0].Ofs_z = Work_d; } while (0);
    Work_a = pData->At_w;
    Work_b = pData->At_h;
    Work_d = pData->At_d;
    pOm->Atd[0].At_w = Work_a;
    pOm->Atd[0].At_h = Work_b;
    pOm->Atd[0].At_d = Work_d;
    pOm->Parts.Be_flg = Pos_z;
    Sup_mode = Sup_flg & 0xC0;
    switch (Sup_mode) {
    case 0:
        pOm->pSuper = D_8009DB00;
        break;
    case 0x40:
        pOm->pSuper = pG->f3A34;
        break;
    case 0x80:
        pOm->pSuper = (void *)((s32)pG->tbl_3C2C[Sup_flg & 0x3F] + 0x24);
        break;
    case 0xC0:
        pOm->pSuper = (void *)((u8 *)&pG->Ob_model[Sup_flg & 0x3F] + 0x54);
        break;
    }
    pTmd = pG->f213C;
    loaded = *(s32 *)((u8 *)(*(s32 *)((u8 *)pTmd + 0x30)) + Om_no * 8 + 4);
    if (loaded != (s32)pTmd) {
        func_8003572C(Om_no, loaded);
    } else {
        pOm->Be_flg = 0;
    }
    func_8008E1AC((u8 *)pOm + 0x74, (u8 *)pOm + 0x24);
    func_8002CEB0(pOm->pSuper, (u8 *)pOm + 0x24, (u8 *)pOm + 0x54);
    Work_a = pData->Cc_ctr;
    Work_b = pData->Cc_wait;
    Work_d = pData->Cc_num;
    if (Work_a & 0xC0) {
        pCc = (OM_LOCK *)((D_800D74EA) - 0x8EA + (D_800D74EA)[0] * 0x4C);
        pCc->f0 = Work_a;
        pCc->f2 = Work_b;
        pCc->f3 = Work_d;
        pCc->f1 = 0;
        pCc->pOm = pOm;
        (D_800D74EA)[0] += 1;
    }
    func_80036E4C(pOm);
    pSce->Data = (OBJ_MODEL_SET *)((u8 *)pData + 0x26);
    return 1;
}
